// src/f4staging/f4blk_1402c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1402c6170
namespace f4m_1402c6170 {
// src: PC_PDB_2019 0x1402c6170 (function name, the parameters apParentScene, apTarget and aeType and the local spref)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, typedef and template argument names and the layouts
// of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSDialogueBranch;
class BGSKeyword;
class BGSSceneAction;
class BGSSoundOutput;
class HandleManager;
class PlayerCharacter;
class TESTopicInfo;
class TESQuest;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE
{
    SAPR_POSITIVE = 0,
    SAPR_NEGATIVE = 1,
    SAPR_NEUTRAL = 2,
    SAPR_QUESTION = 3,
    SAPR_COUNT = 4,
    SAPR_NONE = 4
};

// src: PDB 1.10.155 (enumeration, the enumerator)
enum DIALOGUE_TYPE
{
    DT_PLAYERDIALOGUE = 0
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum DIALOGUE_SUBTYPE
{
    DST_PLAYERDIALOGUE_CUSTOM = 0,
    DST_PLAYERDIALOGUE_PLAYER_RUMOR = 2
};

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90 (the TESObjectREFR instance)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = DAT_1438cd030[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class, the first two bases, the destructor)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PC_PDB_2019 0x140eb8a10 (ClearRumorInfos); src: PDB 1.10.155 (class, base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    void ClearRumorInfos();

    uint8_t unknown490[0x980];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PC_PDB_2019 0x1405dcf60 (GetAliasedRef, its parameter aiAliasID); src: PDB 1.10.155 (class; the size, 0x2f0)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aiAliasID) const;

    uint8_t unknown000[0x2f0];
};

// src: PC_PDB_2019 0x14061a7a0 (GetMatchingInfo, its parameters apSpeaker and apTarget); src: PDB 1.10.155 (class; the size, 0x78)
class TESTopic
{
public:
    TESTopicInfo* GetMatchingInfo(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget) const;

    uint8_t unknown000[0x78];
};

class BGSScene;

// src: PDB 1.10.155 (class; the member at its offset, the size, 0xe8)
class BGSScene
{
public:
    uint8_t unknown000[0xa8];
    TESQuest* pParentQuest;   // a8
    uint8_t unknown0b0[0x38];
};

// src: PC_PDB_2019 0x1407fa8e0 (GetRunningQuestTopicInfo, its parameters aeType, aeSubtype, apActor, apTarget, apPrevTopic,
// apBranch and apKeyword); src: PDB 1.10.155 (class; the size, 0x108)
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apActor,
                                           TESObjectREFR* apTarget, TESTopic* apPrevTopic, BGSDialogueBranch* apBranch,
                                           BGSKeyword* apKeyword);

    uint8_t unknown000[0x108];
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155),
// which the game reads where the code calls QInstance().
extern BGSStoryTeller* DAT_1458d0778;   // BGSStoryTeller's pinstanceS (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, the destructor, members; the size, 0x20)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    uint8_t unknown014[0xc];
};

// BGSSceneActionConversationBase::pResponseUsesSubtypeFlagA (src: PDB 1.10.155), the subtype flag table: a static member
// the shared map does not name, so it is read through its address inside the two accessors that read it.
extern unsigned int DAT_1436e0238[8];

// src: PDB 1.10.155 (class, base, the static member, members, the destructor, QResponseTopic, QResponseSubtypeKeyword and
// QResponseUsesSubtype with its parameter aeType; the size, 0x90)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    static unsigned int pResponseUsesSubtypeFlagA[8];

    TESTopic* QResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    BGSKeyword* QResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    bool QResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;

    TESTopic* pResponseTopicsA[4];             // 20
    BGSKeyword* pResponseSubtypeKeywordsA[4];  // 40
    uint8_t unknown060[0x30];
};

// src: PDB 1.10.155 (class, base, the members, the destructor, QNPCResponseTopic, QNPCResponseSubtypeKeyword and
// QNPCResponseUsesSubtype with its parameter aeType, GetCurrentTopicInfo; the size, 0xe8)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopic* QNPCResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    BGSKeyword* QNPCResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    bool QNPCResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    TESTopicInfo* GetCurrentTopicInfo(BGSScene* apParentScene, TESObjectREFR* apTarget,
                                      SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;

    unsigned int iDialogueTarget;                  // 90
    uint8_t unknown094[0x4];
    TESTopic* pNPCResponseTopicsA[4];              // 98
    BGSKeyword* pNPCResponseSubtypeKeywordsA[4];   // b8
    TESTopic* pTopic;                              // d8
    SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;   // e0
    uint8_t unknown0e4[0x4];
};

TESTopic* BGSSceneActionConversationBase::QResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pResponseTopicsA[aeType];
}

BGSKeyword* BGSSceneActionConversationBase::QResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pResponseSubtypeKeywordsA[aeType];
}

bool BGSSceneActionConversationBase::QResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return (iFlags & DAT_1436e0238[aeType]) != 0;
}

TESTopic* BGSSceneActionPlayerDialogue::QNPCResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pNPCResponseTopicsA[aeType];
}

BGSKeyword* BGSSceneActionPlayerDialogue::QNPCResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return pNPCResponseSubtypeKeywordsA[aeType];
}

bool BGSSceneActionPlayerDialogue::QNPCResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    return (iFlags & DAT_1436e0238[aeType + SAPR_COUNT]) != 0;
}

// src: PC_PDB_2019 0x1402c6170
TESTopicInfo* BGSSceneActionPlayerDialogue::GetCurrentTopicInfo(BGSScene* apParentScene, TESObjectREFR* apTarget,
                                                                SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const
{
    TESTopicInfo* pTopicInfo = 0;   // Q14: the topic info found, kept for the bytes (the PDB lists no such local)
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
        apParentScene->pParentQuest->GetAliasedRef(iActorID));

    if (aeType == SAPR_NONE)
        aeType = ePlayerInput;

    if (aeType != SAPR_NONE)
    {
        if (apTarget != DAT_145aa4388)
        {
            if (QResponseUsesSubtype(aeType))
            {
                BGSKeyword* pKeyword = QResponseSubtypeKeyword(aeType);
                DIALOGUE_SUBTYPE eSubtype = pKeyword ? DST_PLAYERDIALOGUE_CUSTOM : DST_PLAYERDIALOGUE_PLAYER_RUMOR;

                pTopicInfo = DAT_1458d0778->GetRunningQuestTopicInfo(
                    DT_PLAYERDIALOGUE, eSubtype, DAT_145aa4388, apTarget, 0, 0, pKeyword);
                if (!pTopicInfo && eSubtype == DST_PLAYERDIALOGUE_PLAYER_RUMOR)
                {
                    DAT_145aa4388->ClearRumorInfos();
                    pTopicInfo = DAT_1458d0778->GetRunningQuestTopicInfo(
                        DT_PLAYERDIALOGUE, eSubtype, DAT_145aa4388, apTarget, 0, 0, QResponseSubtypeKeyword(aeType));
                }
            }
            else
            {
                TESTopic* pTopic = QResponseTopic(aeType);
                if (pTopic)
                    pTopicInfo = pTopic->GetMatchingInfo(DAT_145aa4388, spref);
            }
        }
        else if (spref)
        {
            if (QNPCResponseUsesSubtype(aeType))
            {
                BGSKeyword* pKeyword = QNPCResponseSubtypeKeyword(aeType);
                DIALOGUE_SUBTYPE eSubtype = pKeyword ? DST_PLAYERDIALOGUE_CUSTOM : DST_PLAYERDIALOGUE_PLAYER_RUMOR;

                pTopicInfo = DAT_1458d0778->GetRunningQuestTopicInfo(
                    DT_PLAYERDIALOGUE, eSubtype, spref, DAT_145aa4388, 0, 0, pKeyword);
                if (!pTopicInfo && eSubtype == DST_PLAYERDIALOGUE_PLAYER_RUMOR)
                {
                    DAT_145aa4388->ClearRumorInfos();
                    pTopicInfo = DAT_1458d0778->GetRunningQuestTopicInfo(
                        DT_PLAYERDIALOGUE, eSubtype, spref, DAT_145aa4388, 0, 0, QNPCResponseSubtypeKeyword(aeType));
                }
            }
            else
            {
                TESTopic* pTopic = QNPCResponseTopic(aeType);
                if (pTopic)
                    pTopicInfo = pTopic->GetMatchingInfo(spref, DAT_145aa4388);
            }
        }
    }

    return pTopicInfo;
}
}   // namespace f4m_1402c6170
