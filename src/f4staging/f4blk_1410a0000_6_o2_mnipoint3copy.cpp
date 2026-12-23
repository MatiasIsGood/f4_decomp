// src/f4staging/f4blk_1410a0000_6_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSPointerHandle.h"

// @f4 0x1410a6610
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1410a6610 {
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BGSSaveGameBuffer;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

void FUN_140e8f180(const AITimeStamp* apTimeStamp, BGSSaveGameBuffer* apBuffer);

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    T iFlags;
};

class BGSSaveLoadBuffer {
public:
    unsigned char* pBuffer;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    template <class T>
    __forceinline void SaveData(T aValue) {
        unsigned int uiEnd = iBufferPosition + sizeof(T);
        if (uiEnd > iBufferSize)
            ExpandBuffer(uiEnd);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiEnd;
    }

    __forceinline static TESObjectREFR* ResolveHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > kCopy = arHandle;
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(kCopy, spRef);
        return spRef.m_pObject;
    }

    __forceinline void SaveHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) {
        NiPointer<TESObjectREFR> spOwned;
        spOwned.m_pObject = ResolveHandle(arHandle);
        SaveFormID(spOwned.m_pObject, 0);
        spOwned.Release();
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

public:
    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class CombatObject : public NiRefObject {
public:
    virtual unsigned int GetObjectID() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatThreat : public CombatObject {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned int iThreatID;                                                         // +0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;      // +0x14
    NiPoint3 ThreatLocation;                                                        // +0x18
    NiPoint3 ThreatAngle;                                                           // +0x24
    float fRadius;                                                                  // +0x30
    float fDamage;                                                                  // +0x34
    float fLength;                                                                  // +0x38
    float fHeight;                                                                  // +0x3c
    float fAngle;                                                                   // +0x40
    float fGravity;                                                                 // +0x44
    AITimeStamp fStartTimeStamp;                                                    // +0x48
    AITimeStamp fEndTimeStamp;                                                      // +0x4c
    CombatFlagsT<int> Flags;                                                        // +0x50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;          // +0x54
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;         // +0x58
    NiPoint3 CachedLinearVelocity;                                                  // +0x5c
    AITimer CachedLinearVelocityTimer;                                              // +0x68
};

// src: PC_PDB_2019 0x1410a6610
void CombatThreat::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(iThreatID, 0);
    apSaveGameBuffer->SaveHandle(hThreatRef);
    unsigned int uiPad;
    if (&uiPad == 0) return;
    apSaveGameBuffer->SaveData(fRadius);
    FUN_140e8f180(&fStartTimeStamp, apSaveGameBuffer);
    FUN_140e8f180(&fEndTimeStamp, apSaveGameBuffer);
    apSaveGameBuffer->SaveData(fDamage);
    apSaveGameBuffer->SaveData(ThreatLocation);
    apSaveGameBuffer->SaveData(ThreatAngle);
    apSaveGameBuffer->SaveData(fLength);
    apSaveGameBuffer->SaveData(fHeight);
    apSaveGameBuffer->SaveData(fAngle);
    apSaveGameBuffer->SaveData(fGravity);
    apSaveGameBuffer->SaveData(CachedLinearVelocity);
    apSaveGameBuffer->SaveHandle(hOwner);
    apSaveGameBuffer->SaveHandle(hTarget);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1410a6610
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
