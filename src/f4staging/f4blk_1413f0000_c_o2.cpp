// src/f4staging/f4blk_1413f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413fc6c0
namespace f4m_1413fc6c0 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0, kFailed = 1 };
class StreamBuffer {
public:
    char header[16];
    char* pCurrent;
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual BSStorageDefs::ErrorCode WriteBytes(uint64_t size, const void* data);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode eError = PrepareStreamBuffer(sizeof(T));
            if (eError != BSStorageDefs::kNone)
                return eError;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            *(T*)pBuffer->pCurrent = aValue;
            pBuffer->pCurrent += sizeof(T);
            return BSStorageDefs::kNone;
        }
        return WriteBytes(sizeof(T), &aValue);
    }

    char intrusiveBase[8];
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);
};

template <int A, int B> class BSUntypedPointerHandle { public: unsigned int h; };
template <class T, class U> class BSPointerHandle { public: unsigned int h; };
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace GameScript {
bool SaveObjectReferenceHandle(BSStorage& arStorage, const ObjectRefHandle& ahRefr);
bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);
}

class FunctorBase {
public:
    virtual ~FunctorBase();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    char base[8];
};

namespace GameScript {
namespace {

class AddItemFunctor : public FunctorBase {
public:
    virtual bool SaveImpl(BSStorage& arStorage) const;

    ObjectRefHandle hRefr;
    unsigned int uiFormID;
    unsigned int uiCount;
    unsigned short usFlags;
    unsigned char ucFlag;
};

// src: PC_PDB_2019 0x1413fc6c0
bool AddItemFunctor::SaveImpl(BSStorage& arStorage) const
{
    if (SaveObjectReferenceHandle(arStorage, hRefr) && WriteFormIDToSave(arStorage, uiFormID) &&
        arStorage.Write<unsigned short>(usFlags) == BSStorageDefs::kNone &&
        arStorage.Write<unsigned int>(uiCount) == BSStorageDefs::kNone &&
        arStorage.Write<bool>(ucFlag != 0) == BSStorageDefs::kNone)
        return true;
    return false;
}

}
}
}   // namespace f4m_1413fc6c0

// @f4 0x1413fc830
namespace f4m_1413fc830 {
// GameScript::`anonymous namespace'::AddItemFunctor::LoadImpl
// src: PC_PDB_2019 0x1413fc830
namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const; // slot 4
    template <class T> bool Load(T& arValue) const
    {
        T kValue;
        if (Read(sizeof(T), (char*)&kValue) != BSStorageDefs::kSuccess)
            return false;
        arValue = kValue;
        return true;
    }
    volatile long iRefCount;
};

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long iRefCount; // +0x08
    };
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM; // +0xb0
};
extern GameVM* DAT_1458d3308; // GameVM::pinstanceS

namespace GameScript {

bool LoadObjectReferenceHandle(const BSStorage& aStorage, BSPointerHandle<TESObjectREFR>& arHandle, bool& arDataValid);
bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& arFormID);

class DelayFunctor
{
public:
    virtual ~DelayFunctor();
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
    volatile long iRefCount;
    unsigned int uiStackID;
};

namespace {

class AddItemFunctor : public DelayFunctor
{
public:
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
    BSPointerHandle<TESObjectREFR> hTarget;            // +0x10
    unsigned int uiItemID;                             // +0x14
    unsigned int uiCount;                              // +0x18
    unsigned short usExtra;                            // +0x1c
    bool bSilent;                                      // +0x1e
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // +0x20
};

bool AddItemFunctor::LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid)
{
    bool bResult = LoadObjectReferenceHandle(aStorage, hTarget, arDataValid) && ReadFormIDFromSave(aStorage, uiItemID);
    if (aScriptSaveVersion >= 7)
        bResult = bResult && aStorage.Load(usExtra);
    else
        usExtra = 0;
    bResult = bResult && aStorage.Load(uiCount);
    unsigned char ucSilent = 0;
    bResult = bResult && aStorage.Load(ucSilent);
    bSilent = ucSilent != 0;
    spVM = DAT_1458d3308->spVM;
    return bResult;
}

}

}
}   // namespace f4m_1413fc830
