// src/f4staging/f4blk_140370000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14037fe10
namespace f4m_14037fe10 {
// The thread's memory-context id.

extern __declspec(thread) uint32_t DAT_146a8c9c0;



// src: PC_PDB_2019 (class name)

class BSReadWriteLock {

public:

    // src: PC_PDB_2019 0x141b109b0

    void LockForWrite();

    // src: PC_PDB_2019 0x141b10c00

    void UnlockWrite();



    uint32_t unk00;

    uint32_t unk04;

};



// src: PC_PDB_2019 (class name)

template <class T>

struct BSAutoLockWriteLockPolicy {

    static void Lock(T& lock) { lock.LockForWrite(); }

    static void Unlock(T& lock) { lock.UnlockWrite(); }

};



// Sets the thread's memory-context id for its lifetime.

struct MemoryContextScope {

    MemoryContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }

    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;

};



class BGSKeyword;



// src: PC_PDB_2019 (class name)

template <class T, class Allocator = BSTArrayHeapAllocator>

class BSTArray : public Allocator, public BSTArrayBase {

public:

    bool empty() const { return size == 0; }

    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }

    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }



    uint32_t Add(const T& item)

    {

        BSTArrayAllocatorFunctor<Allocator> functor(this);

        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));

        if (index != 0xFFFFFFFF) {

            new (static_cast<T*>(this->data) + index) T(item);

        }

        return index;

    }



    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

};



// src: PC_PDB_2019 (class name)

class TESForm {

public:

    virtual void Vfunc00();

    virtual void Vfunc01();

    virtual void Vfunc02();

    virtual void Vfunc03();

    virtual void Vfunc04();

    virtual void Vfunc05();

    virtual void Vfunc06();

    virtual void Vfunc07();

    virtual void Vfunc08();

    virtual void Vfunc09();

    virtual void Vfunc0A();

    virtual void Vfunc0B();

    virtual void Vfunc0C();

    // src: PC_PDB_2019 (TESForm::AddChange)

    virtual void AddChange(uint32_t auiChangeFlags);

};



// src: PC_PDB_2019 (class name)

class BGSLocation : public TESForm {

public:

    // src: PC_PDB_2019

    struct KEYWORD_DATA {

        BGSKeyword* pKeyword;

        float fData;

    };



    void SetKeywordData(BGSKeyword* apKeyword, float afVal);



    KEYWORD_DATA* GetKeywordDataImpl(BGSKeyword* apKeyword)

    {

        KEYWORD_DATA* pResult = 0;

        for (KEYWORD_DATA *it = KeywordDataA.begin(), *last = KeywordDataA.end(); it != last; ++it) {

            if (it->pKeyword == apKeyword) {

                pResult = it;

                break;

            }

        }

        return pResult;

    }



    uint8_t unk08[0x108];

    BSTArray<KEYWORD_DATA> KeywordDataA;  // +0x110

    BSSpinLock LocLoadedLock;  // +0x128

    uint32_t uiLastChecked;  // +0x130

    bool bCleared;  // +0x134

    bool bEverCleared;  // +0x135

    BSReadWriteLock kLocker;  // +0x138

};



// src: PC_PDB_2019 0x14037fe10

void BGSLocation::SetKeywordData(BGSKeyword* apKeyword, float afVal)

{

    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(kLocker);

    MemoryContextScope context(0x68);



    KEYWORD_DATA* pData = GetKeywordDataImpl(apKeyword);

    if (!pData && afVal != 0.0f) {

        BSTArray<KEYWORD_DATA>& kArray = KeywordDataA;

        KEYWORD_DATA temp;

        temp.pKeyword = apKeyword;

        temp.fData = 0.0f;

        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&kArray);

        uint32_t uiIndex = kArray.AddUninitialized(functor, kArray.capacity, sizeof(KEYWORD_DATA));

        if (uiIndex != 0xFFFFFFFF) {

            new (&kArray[uiIndex]) KEYWORD_DATA(temp);

        }

        pData = &kArray[uiIndex];

    }

    if (pData) {

        pData->fData = afVal;

    }



    AddChange(0x40000000);

}
}   // namespace f4m_14037fe10
