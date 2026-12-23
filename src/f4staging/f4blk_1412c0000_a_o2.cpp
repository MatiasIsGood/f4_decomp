// src/f4staging/f4blk_1412c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1412ca100
namespace f4m_1412ca100 {
struct AnimationCallback {
    virtual ~AnimationCallback() throw();
    volatile long references;
};

struct CallbackName {
    char reserved[8];
    const void* name;
};

struct AnimationCallbackManager;
extern AnimationCallbackManager* DAT_145adc8f8;

void FUN_1412cbd10(AnimationCallbackManager* manager, AnimationCallback* const* callback, const void* const* name) throw();

int FUN_1412ca100(AnimationCallback* callback, const CallbackName* registration) {
    AnimationCallback* const retained = callback;
    if (callback)
        _InterlockedIncrement(&callback->references);
    FUN_1412cbd10(DAT_145adc8f8, &retained, &registration->name);
    if (callback) {
        if (_InterlockedDecrement(&callback->references) == 0)
            delete callback;
    }
    return 0;
}
}   // namespace f4m_1412ca100

// @f4 0x1412ca670
namespace f4m_1412ca670 {
// A script object smart pointer; the intrusive pointer is its first field.  // src: PDB 1.10.155
struct ObjectSmartPointer {
    void* pPtr;
};

// The callback scatter table begins at offset 0x18.  // src: PDB 1.10.155
struct AnimationCallbacks {
    char pad0[0x18];
    char kCallbackList;
};

void FUN_1426ed160(void* pObject);                       // BSScript::Object::IncRef  // src: PDB 1.10.155
unsigned int FUN_1426ed210(void* pObject);               // BSScript::Object::DecRef  // src: PDB 1.10.155
void FUN_1426ebfa0(void* pObject);                       // BSScript::Object::~Object  // src: PDB 1.10.155
void FUN_1412cd450(void* table, const void* functor);     // ConditionalRemoveImpl  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, unsigned int* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// GameScript::Internal::AnimationCallbacks::RemoveAllEvents  // src: PDB 1.10.155
void FUN_1412ca670(AnimationCallbacks* thisPtr, const ObjectSmartPointer* aspTargetObj)
{
    void* pPtr = aspTargetObj->pPtr;
    void* cleanupFunctor = pPtr;

    if (pPtr != nullptr)
        FUN_1426ed160(pPtr);

    FUN_1412cd450(&thisPtr->kCallbackList, &cleanupFunctor);

    if (pPtr != nullptr && FUN_1426ed210(pPtr) == 0)
    {
        FUN_1426ebfa0(pPtr);

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
    }
}
}   // namespace f4m_1412ca670

// @f4 0x1412caa50
namespace f4m_1412caa50 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer_1412caa50
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint32_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kNone)
            {
                StreamBuffer_1412caa50* b = upStreamBuffer;
                *b->cursor = akValue;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(sizeof(T), &akValue);
        }
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer_1412caa50* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

namespace BSScript { class IVMSaveLoadInterface; }

namespace GameScript {
bool WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID);

namespace Internal {

struct SaveMapFunctor_1412caa50
{
    bool bSuccess;                                  // 0x00
    BSStorage* pStorage;                            // 0x08
    const BSScript::IVMSaveLoadInterface* pInterface;   // 0x10
};

// BSTScatterTableBase<...BSFixedString, BSTSmartPointer<CallbackList>...>
struct CallbackTableBase_1412caa50
{
    uint32_t pad00;
    uint32_t uiCapacity;                            // 0x04
    uint32_t uiFreeCount;                           // 0x08
    uint32_t pad0c;
    void* pSentinel;                                // 0x10
    uint64_t pad18;
    void* pEntries;                                 // 0x20

    uint32_t size() const { return uiCapacity - uiFreeCount; }
    void ForEach(SaveMapFunctor_1412caa50& arFunctor) const { FUN_1412ce1c0(arFunctor); }
    // ForEachImpl<GameScript::`anonymous namespace'::SaveMapFunctor<...> >
    void FUN_1412ce1c0(SaveMapFunctor_1412caa50& arFunctor) const;
};

struct CallbackMapHead_1412caa50 { uint64_t pad; };

// BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable>
struct CallbackMap_1412caa50 : CallbackMapHead_1412caa50, CallbackTableBase_1412caa50
{
};

class AnimationCallbacks
{
public:
    bool Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const;

    char pad00[0xc];
    unsigned int uiFormID;                          // 0x0c
    CallbackMap_1412caa50 kCallbackList;            // 0x10
};

// src: PC_PDB_2019 0x1412caa50
bool AnimationCallbacks::Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const
{
    if (WriteFormIDToSave(arkStorage, uiFormID))
    {
        uint32_t count = kCallbackList.size();
        if (arkStorage.Write(count) == BSStorageDefs::kNone)
        {
            SaveMapFunctor_1412caa50 kfunctor;
            kfunctor.bSuccess = true;
            kfunctor.pStorage = &arkStorage;
            kfunctor.pInterface = &akSaveLoadInterface;
            kCallbackList.ForEach(kfunctor);
            return kfunctor.bSuccess;
        }
    }
    return false;
}

}
}
}   // namespace f4m_1412caa50

// @f4 0x1412caef0
namespace f4m_1412caef0 {
uint64_t FUN_1412cdb50(uint64_t, uint64_t);

uint64_t FUN_1412caef0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    localState1.value3 = arg4;
    localState1.value4 = arg5;
    const uint64_t callResult1 = FUN_1412cdb50((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_1412caef0
