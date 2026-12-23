// src/f4staging/f4blk_1412d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1412d9080
namespace f4m_1412d9080 {
// src: PC_PDB_2019 0x1412d9080

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_14380b258[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment {};
    class TerminalFragments;
private:
    void GetOrCreateTerminalFragments(uint32_t auiFormID, BSTSmartPointer<TerminalFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage> >, 8> InnerMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>, BSTScatterTableDefaultKVStorage> >, 8> OuterMapTraits;

extern "C" void FUN_1412df4e0(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>&);
extern "C" bool FUN_1412dad70(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::TerminalFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<InnerMapTraits> kInner;

    __forceinline TerminalFragments() : iRefCount(0) {
        (&kInner.pSentinel)[0] = DAT_14380b258;
        kInner.uiSize = 0;
        kInner.uiFreeCount = 0;
        kInner.uiLastFree = 0;
        kInner.pEntries = 0;
    }
    __forceinline void Destroy() {
        kInner.ClearTable(FUN_1412df4e0, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = uiNew; }
    __forceinline ~BSAutoMemContext() { DAT_146a8c9c0 = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreateTerminalFragments(uint32_t auiFormID, BSTSmartPointer<TerminalFragments>& arspFragments) {
    BSTScatterTableBase<OuterMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<OuterMapTraits>*>(reinterpret_cast<char*>(this) + 0x120);
    if (!pMap->GetAt(auiFormID, arspFragments) || !arspFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        arspFragments = new TerminalFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!FUN_1412dad70(pMap, pMap->pEntries, uiH, &auiFormID, &arspFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace f4m_1412d9080
