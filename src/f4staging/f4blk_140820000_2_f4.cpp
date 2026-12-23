// src/f4staging/f4blk_140820000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140822510
namespace f4m_140822510 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    unsigned int QLength() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
private:
    BSStringPool::Entry* pData;
};

struct BSAnimationGraphEvent
{
    const __int64 uiHolderIDC;
    const BSFixedString TagC;
    const BSFixedString PayloadC;
};

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle
{
public:
    enum {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };
    unsigned int uiHandle; // name inferred
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // member name inferred

class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool SetBoneCulled(const BSFixedString&, bool);
};
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};
class HandleManager;
// One slot of the global reference handle table (names are guesses).
struct HandleEntry {
    unsigned int iBits;             // 0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;     // 0x08
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Inline in the engine header; the game keeps one out-of-line copy of each form.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex) {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }

};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
struct BGSAnimSoundEvent
{
    // Member names inferred from the event construction.
    __int64 uiHolderID;
    BSFixedString Tag;
    BSFixedString uiUnknown10; // meaning unknown
    BSFixedString Payload;
    ObjectRefHandle hOwner;

    BGSAnimSoundEvent(ObjectRefHandle owner, const BSAnimationGraphEvent& event)
        : uiHolderID(owner.uiHandle), Tag(event.TagC), Payload(event.PayloadC), hOwner(owner) {}
};
enum BSEventNotifyControl { kContinue };
namespace BGSAnimSoundStateManager
{
    bool IsAnimSoundTag(const BSFixedString&, unsigned int);
    BSEventNotifyControl ProcessEvent(const BGSAnimSoundEvent&);
}
extern BSFixedString DAT_1458d53d8;
extern BSFixedString DAT_145a58960; // UncullBoneTagC

template<class T> class BSTEventSource;
template<class T> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class BSIntrusiveRefCounted { unsigned int m_refCount; };
class BSAnimationGraphManager;
class BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { T* pPtr; };
class WeaponAnimationGraphManagerHolder : public IAnimationGraphManagerHolder,
    public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent&, BSTEventSource<BSAnimationGraphEvent>*);
private:
    BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;
    ObjectRefHandle hOwner;
};

// src: PC_PDB_2019 0x140822510
BSEventNotifyControl WeaponAnimationGraphManagerHolder::ProcessEvent(
    const BSAnimationGraphEvent& arEvtC, BSTEventSource<BSAnimationGraphEvent>*)
{
    if (BGSAnimSoundStateManager::IsAnimSoundTag(arEvtC.TagC, arEvtC.PayloadC.QLength()))
    {
        BGSAnimSoundStateManager::ProcessEvent(BGSAnimSoundEvent(hOwner, arEvtC));
    }
    else if (arEvtC.TagC == DAT_1458d53d8 && arEvtC.PayloadC.QLength())
    {
        NiPointer<TESObjectREFR> spownerRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hOwner, spownerRef);
        if (spownerRef)
            spownerRef->SetBoneCulled(arEvtC.PayloadC, true);
    }
    else if (arEvtC.TagC == DAT_145a58960 && arEvtC.PayloadC.QLength())
    {
        NiPointer<TESObjectREFR> spownerRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hOwner, spownerRef);
        if (spownerRef)
            spownerRef->SetBoneCulled(arEvtC.PayloadC, false);
    }
    return kContinue;
}
}   // namespace f4m_140822510
