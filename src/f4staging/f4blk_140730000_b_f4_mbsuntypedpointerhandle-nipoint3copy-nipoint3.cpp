// src/f4staging/f4blk_140730000_b_f4_mbsuntypedpointerhandle-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14073b490
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14073b490 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14073b490 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and
// template arguments of the stand-in types; template parameter names (TObject, T, Manager, TUntyped)
// are ours; untouched ranges are gaps named by their offset)

class Actor;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class HandleManager;
class NiAVObject;
class NiNode;
class NiRTTI;
class TESObjectCELL;
class bhkWorld;
struct PositionPlayerEvent;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, member, the constructors, the destructor and QString, with their parameters);
// the kit's BSFixedString.h is flag-only and declares no member, so this private stand-in carries the PDB's
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function, its function-local static empty)
// The shared empty fixed string, inlined here from its helper: a function-local static the checker binds by its
// guard, object and destructor names where the map names them.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the
// game's own copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the
// object, kept only while the entry is in use, of the handle's age, and still names that entry; a stale handle
// is cleared
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructors and their parameters)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x110 - 0x30];
};

// src: PDB 1.10.155 (base; the size, 0xf0)
class TESObjectCELL : public TESForm
{
public:
    uint8_t unknown020[0xf0 - 0x20];
};

// src: PDB 1.10.155 (base, the destructor, the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
};

// src: PDB 1.10.155 (base, GetName, members at their offsets, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;     // 10
    uint8_t unknown018[0x10];  // 18
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xf8];
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x10)
class NiQuaternion
{
public:
    float m_fW; // 00
    float m_fX; // 04
    float m_fY; // 08
    float m_fZ; // 0c
};

namespace BSResource
{
    // src: PDB 1.10.155 (struct, base, members at their offsets, the size, 0x8)
    struct FileID
    {
        unsigned int uiFile; // 00
        unsigned int uiExt;  // 04
    };

    // src: PDB 1.10.155 (struct, base, member at its offset, the size, 0xc)
    struct ID : public FileID
    {
        unsigned int uiDir; // 08
    };
}

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (base, the virtual destructor and slots 1 to 3, SaveFormID, SaveString, SaveDataEndian, the
// SaveData overloads for NiQuaternion, NiPoint3 and unsigned int and the member template SaveSimpleData with their
// parameters, members at their offsets, ExpandBuffer and its parameter, the size, 0x18); SaveData writes a value of
// its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed,
// as the game's own copies of them do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiQuaternion* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiQuaternion))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiMinSize);
};

// src: PDB 1.10.155 (base, members at their offsets, SaveGame and its parameter, the size, 0x30)
class BSTempEffect : public NiObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    float fLifetime;           // 10
    uint8_t unknown014[0x4];   // 14
    TESObjectCELL* pCell;      // 18
    float fAge;                // 20
    bool bInitialized;         // 24
    uint8_t unknown025[0x3];   // 25
    unsigned int uiEffectID;   // 28
};

// src: PDB 1.10.155 (bases, the nested class BoneAdjustment, SaveGame and its parameter, members at their offsets,
// the size, 0xb8)
class BSTerrainEffect : public BSTempEffect, public BSTEventSink<PositionPlayerEvent>
{
public:
    class BoneAdjustment;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    NiQuaternion Orientation;                                              // 38
    NiPoint3 Position;                                                     // 48
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> TerrainAdjustmentsA; // 58
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> DynamicAdjustmentsA; // 70
    NiPointer<NiNode> spModel;                                             // 88
    BSResource::ID ModelID;                                                // 90
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget; // 9c
    NiPointer<bhkWorld> spPhysWorld;                                       // a0
    unsigned int uiPhysGroup;                                              // a8
    uint8_t unknown0ac[0x4];                                               // ac
    NiPointer<NiAVObject> spFollowNode;                                    // b0
};

void BSTerrainEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSTempEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&Orientation, sizeof(Orientation), 0);
    apSaveGameBuffer->SaveData(&Position, sizeof(Position), 0);
    apSaveGameBuffer->SaveDataEndian(&ModelID, sizeof(ModelID), 1, 0);
    apSaveGameBuffer->SaveString((spFollowNode ? spFollowNode->GetName() : BSShaderDataEmptyPath()).QString(), 0);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetCopy(hTarget); // Q14: the target handle copy passed for resolution, kept for the bytes (the PDB lists no such local; the member itself, a temporary copy and a const reference each make the target DIFFER)
    apSaveGameBuffer->SaveFormID(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(hTargetCopy), 0);
    apSaveGameBuffer->SaveFormID(pCell, 0);
    apSaveGameBuffer->SaveData(&uiPhysGroup, sizeof(uiPhysGroup), 0);
}
}   // namespace f4m_14073b490
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
