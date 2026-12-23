// src/f4staging/f4blk_140f80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140f8e370
namespace f4m_140f8e370 {
class HandleManager;

// src: PC_PDB_2019 (TESObjectANIO: an animation object form)
class TESObjectANIO : public TESForm
{
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BGSSaveGameBuffer, 0x18 bytes)
class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);

    void* pVTable;                // 0x00
    void* pBuffer;                // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;     // 0x10
    unsigned int iBufferPosition; // 0x14
};

// src: PC_PDB_2019 (IAnimationStreamWrite: the writer the animation graphs save through)
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
    virtual bool WriteFloat(const float& arValue) = 0;
    virtual bool WriteInt(const int& arValue) = 0;
    virtual bool WriteString(const char* apValue) = 0;
    virtual bool WriteFixedString(const void* apValue) = 0;
    virtual bool WritePoint3(const void* apValue) = 0;
    virtual bool WriteQuaternion(const void* apValue) = 0;
    virtual bool WriteBool(const bool& arValue) = 0;
    virtual bool WriteChar(const char& arValue) = 0;
    virtual bool WriteUChar(const unsigned char& arValue) = 0;
    virtual bool WriteShort(const short& arValue) = 0;
    virtual bool WriteUShort(const unsigned short& arValue) = 0;
    virtual bool WriteUInt(const unsigned int& arValue) = 0;
};

// src: PC_PDB_2019 (AnimationStreamSaveGame: writes into a save game buffer)
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual ~AnimationStreamSaveGame();
    virtual bool WriteFloat(const float& arValue);
    virtual bool WriteInt(const int& arValue);
    virtual bool WriteString(const char* apValue);
    virtual bool WriteFixedString(const void* apValue);
    virtual bool WritePoint3(const void* apValue);
    virtual bool WriteQuaternion(const void* apValue);
    virtual bool WriteBool(const bool& arValue);
    virtual bool WriteChar(const char& arValue);
    virtual bool WriteUChar(const unsigned char& arValue);
    virtual bool WriteShort(const short& arValue);
    virtual bool WriteUShort(const unsigned short& arValue);
    virtual bool WriteUInt(const unsigned int& arValue);

    BGSSaveGameBuffer* pBuffer;   // 0x08
};

// src: PC_PDB_2019 (AnimationObject: an animation object held by a reference)
class AnimationObject
{
public:
    // IAnimationGraphManagerHolder::SaveAnimationGraphManager (AnimationObject derives from it first)
    bool FUN_14081d000(IAnimationStreamWrite& arStream, bool abSaveGraph) const;

    void* pVTable;                // 0x00
    char cData08[0x1c - 0x08];
    ObjectRefHandle hRef;         // 0x1c
    TESObjectANIO* pAnimObject;   // 0x20
};

// src: PC_PDB_2019 (the save game version holder)
struct SaveGameVersion
{
    char cData00[0x18];
    unsigned int uiVersion;   // 0x18
};
extern SaveGameVersion* DAT_1459d75c0;

// src: PC_PDB_2019 (AnimationObjects, 0x30 bytes)
class AnimationObjects
{
public:
    // A position in the animation object array.
    class iterator
    {
    public:
        explicit iterator(AnimationObject** appItem) : ppItem(appItem) {}
        AnimationObject*& operator*() const { return *ppItem; }
        iterator& operator++() { ++ppItem; return *this; }
        bool operator!=(const iterator& arOther) const { return ppItem != arOther.ppItem; }

        AnimationObject** ppItem;
    };

    iterator begin()
    {
        AnimationObject** ppFirst = 0;
        if (uiSize)
            ppFirst = pData;
        return iterator(ppFirst);
    }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    void SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer);

    void* pVTable;                       // 0x00
    AnimationObject** pData;             // 0x08 (AnimObject: BSTArray<BSTSmartPointer<AnimationObject>>)
    unsigned int uiCapacity;             // 0x10
    unsigned int uiPad14;
    unsigned int uiSize;                 // 0x18
    unsigned int uiPad1c;
    void* pInputEnableLayer;             // 0x20
    unsigned int iInputLayerID;          // 0x28
    unsigned int ObjectALock;            // 0x2c
};

// Saves each animation object: the reference it plays on, its animation form and its graph, or empty entries.
// src: PC_PDB_2019 0x140f8e370
void AnimationObjects::SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        AnimationStreamSaveGame saveStream(apSaveGameBuffer);
        const unsigned int uiVersion = DAT_1459d75c0->uiVersion;
        static_cast<IAnimationStreamWrite&>(saveStream).WriteUInt(uiVersion);
        BGSSaveGameBuffer*& rpBuffer = apSaveGameBuffer;   // Q14: the loop reaches the buffer through a reference
        iterator it = begin();
        iterator& rit = it;   // Q14: the loop steps through a reference to the iterator
        for (const iterator itEnd = end(); rit != itEnd; ++rit)
        {
            if (*rit && (*rit)->pAnimObject)
            {
                {
                    ObjectRefHandle hRef = (*rit)->hRef;
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                    rpBuffer->SaveFormID(spRef, 0);
                }
                rpBuffer->SaveFormID((*rit)->pAnimObject->iFormID, 0);
                (*rit)->FUN_14081d000(saveStream, true);
            }
            else
            {
                rpBuffer->SaveFormID(0u, 0);
                rpBuffer->SaveFormID(0u, 0);
                const bool bSaveGraph = false;
                static_cast<IAnimationStreamWrite&>(saveStream).WriteBool(bSaveGraph);
            }
        }
    }
}
}   // namespace f4m_140f8e370

// @f4 0x140f8e510
namespace f4m_140f8e510 {
template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

extern uint32_t DAT_1438cce04;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    bool operator==(const BSPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }

    uint32_t uiHandle;
};

class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    char pad08[0x28 - 8];
    uint32_t uiRefCount;   // 28
};

class TESObjectANIO : public TESForm {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<TESObjectREFR>();
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion() const;

    bool LoadFormID(unsigned int& arFormID);
};

struct IAnimationStreamRead_FUN_140f8f910 {
    virtual void Unk00();
    ~IAnimationStreamRead_FUN_140f8f910();
};

class IAnimationStreamRead : public IAnimationStreamRead_FUN_140f8f910 {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool ReadImpl(unsigned int& arValue) = 0;

    bool Read(unsigned int& arValue) { return ReadImpl(arValue); }
};

class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    AnimationStreamLoadGame(BGSLoadGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual bool ReadImpl(unsigned int& arValue);

    BGSLoadGameBuffer* pBuffer;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    long iRefCount;   // 08
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            p->DecRefCount();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    bool LoadAnimationGraphManager(IAnimationStreamRead& arStream);
    static bool LoadAnimationGraphManager(IAnimationStreamRead& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arManager);
};

class QueuedAnimationObject;

class AnimationObject : public IAnimationGraphManagerHolder {
public:
    char pad08[0x1c - 8];
    BSPointerHandle<TESObjectREFR> hRef;     // 1c
    TESObjectANIO* pANIO;                    // 20
    void* pLoaded;                           // 28
    QueuedAnimationObject* pQueued;          // 30
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

template <class T, class Buffer>
struct BSTSingletonSDM {
    uint8_t unk00;
};

struct BSTSingletonSDMOpStaticBuffer;
class BSInputEnableLayer;

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    void LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer);
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    bool Loaded(QueuedAnimationObject* apQueued, bool abForce);

    BSTArray<BSTSmartPointer<AnimationObject>, BSTArrayHeapAllocator> AnimObject;   // 08
    BSTSmartPointer<BSInputEnableLayer> pInputEnableLayer;                          // 20
    unsigned int iInputLayerID;                                                     // 28
    uint32_t ObjectALock;                                                           // 2c
};

// src: PC_PDB_2019 0x140f8e510
void AnimationObjects::LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer && apLoadGameBuffer->GetVersion() >= 0x11) {
        AnimationStreamLoadGame loadStream(apLoadGameBuffer);
        unsigned int count = 0;
        loadStream.Read(count);
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int refID = 0;
            apLoadGameBuffer->LoadFormID(refID);
            BSPointerHandle<TESObjectREFR> href;
            href = GetHandle(dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(refID)));
            unsigned int anioID = 0;
            apLoadGameBuffer->LoadFormID(anioID);
            TESObjectANIO* panio = dynamic_cast<TESObjectANIO*>(TESForm::GetFormByNumericID(anioID));
            for (unsigned int j = 0; j < AnimObject.size; ++j) {
                AnimationObject* pobject = AnimObject[j];
                if (pobject && pobject->hRef == href && pobject->pANIO == panio && !pobject->pLoaded)
                    Loaded(pobject->pQueued, false);
            }
            bool bfound = false;
            bool* apfound[1] = { &bfound };
            for (BSTSmartPointer<AnimationObject>& spobject : AnimObject) {
                if (spobject && spobject->hRef == href && spobject->pANIO) {
                    spobject->LoadAnimationGraphManager(loadStream);
                    *apfound[0] = true;
                    break;
                }
            }
            if (!bfound) {
                BSTSmartPointer<BSAnimationGraphManager> spmanager;
                IAnimationGraphManagerHolder::LoadAnimationGraphManager(loadStream, spmanager);
            }
        }
    } else {
        LoadGame(apLoadGameBuffer);
    }
}
}   // namespace f4m_140f8e510
