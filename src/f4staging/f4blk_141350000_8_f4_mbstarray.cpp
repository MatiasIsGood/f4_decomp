// src/f4staging/f4blk_141350000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141358f50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141358f50 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // Reads one value; the target is written only on success.  src: reasoned name
    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = value;
        return eResult;
    }

    unsigned int uiRefCount;    // 0x08 (BSIntrusiveRefCounted)
    void* upStreamBuffer;       // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;       // 0x18
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer over an intrusive count at +8)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::IVirtualMachine: BSIntrusiveRefCounted at +8)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

    unsigned int uiRefCount;    // 0x08 (BSIntrusiveRefCounted)
};
}

// src: reasoned layout (GameVM, a BSTSingletonSDM: the virtual machine smart pointer at +0xb0)
class GameVM
{
public:
    static GameVM* GetSingleton();
    const BSTSmartPointer<BSScript::IVirtualMachine>& GetVM() const { return spVM; }

    char unk000[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;    // 0xb0
};

extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS (BSTSingletonSDM<GameVM>)

inline GameVM* GameVM::GetSingleton() { return DAT_1458d3308; }

// src: PC_PDB_2019 (bscore/bstarray.h; Clear(bool) and the private DestructItems(unsigned int, unsigned int) are the
// map's BSTArray members, e.g. 0x1413517b0 and 0x140241c30, whose kept copies have this body)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory = true)   // src: reasoned parameter name
    {
        if (data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

public:
    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[uiIndex]) T(aItem);
        return uiIndex;
    }
};

namespace GameScript
{
// src: reasoned layout (GameScript::SuspendedScript, 16 bytes: the stack id and the virtual machine that owns it;
// the map's SuspendedScript::Save 0x141358d40 is its counterpart)
struct SuspendedScript
{
    SuspendedScript() : uiStackID(0) { spVM = GameVM::GetSingleton()->GetVM(); }

    unsigned int uiStackID;                             // 0x00
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;    // 0x08
};

bool LoadSuspendedScriptArray(const BSStorage& akStorage, BSTArray<SuspendedScript, BSTArrayHeapAllocator>& arkSuspendedScripts);
}

// src: PC_PDB_2019 0x141358f50
bool GameScript::LoadSuspendedScriptArray(const BSStorage& akStorage, BSTArray<SuspendedScript, BSTArrayHeapAllocator>& arkSuspendedScripts)
{
    arkSuspendedScripts.Clear();
    unsigned int uiCount = 0;
    bool bSuccess = akStorage.Read(uiCount) == BSStorageDefs::kSuccess;
    for (unsigned int i = 0; i < uiCount && bSuccess; ++i)
    {
        SuspendedScript kscript;
        bSuccess = akStorage.Read(kscript.uiStackID) == BSStorageDefs::kSuccess;
        if (bSuccess)
            arkSuspendedScripts.Add(kscript);
    }
    return bSuccess;
}
}   // namespace f4m_141358f50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
