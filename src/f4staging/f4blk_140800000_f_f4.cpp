// src/f4staging/f4blk_140800000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14080f830
namespace f4m_14080f830 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
    unsigned uiWriterThread;
    volatile unsigned uiLockCount;
};
template<class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
template<class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    T* operator->() const { return pEntry; }
    T* pEntry;
};
template<unsigned N> class BSTSmallArrayHeapAllocator {
public:
    unsigned uiCapacity;
    union { void* pHeapBuffer; char cLocalBuffer[N]; }; // inline storage for N bytes of elements
};
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    void push_back(const T& item) {
        BSTArrayAllocatorFunctor<A> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(item);
    }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

class BSTransformDeltaEvent;
template<class T> class BSTEventSource;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
class BSIntrusiveRefCounted { public: unsigned int uiRefCount; };
class __declspec(align(16)) NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle { public: unsigned uiHandle; };
class TESObjectREFR;
template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR> RefrHandle;

class CFilter { public: uint16_t sCollisionLayer; uint16_t sGroup; };
class hknpCharacterState { public: enum hknpCharacterStateType { kUnknown }; };
class hknpCharacterContext { public: hknpCharacterState::hknpCharacterStateType getState() const; };
class bhkNPCollisionObject { public: CFilter GetCollisionFilterInfo() const; };
class bhkCharacterController : public bhkNPCollisionObject {
public:
    uint64_t uiUnknown08[84]; // layout of the leading members unknown
    hknpCharacterContext context;
    uint64_t uiUnknown2A8[11]; // layout unknown
    uint32_t uiUnknown300;
    uint32_t uiUnknown304;
};
class TESObjectREFR { public: RefrHandle GetHandle(); };
class Actor : public TESObjectREFR { public: bhkCharacterController* GetCharController() const; };

struct CharacterData {
    NiTransform uiUnknown00, uiUnknown40, uiUnknown80, uiUnknownC0; // meaning unknown
    BSFixedString uiUnknown100; // meaning unknown
    RefrHandle hRefr;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> Sources;
    BSFixedString uiUnknown128; // meaning unknown
    unsigned uiUnknown130, uiUnknown134, uiCollisionFilterInfo, uiCharacterState, uiUnknown140; // meaning unknown
};
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    typedef BSTArray<CharacterData, BSTArrayHeapAllocator> CharacterArray;
    void SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource);
    BSTArray<CharacterData, BSTArrayHeapAllocator> CurSceneCharactersA;
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<8> > AllSceneCharactersA;
    BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080f830
void BGSSynchronizedAnimationInstance::SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(CharacterALock);
    for (CharacterArray::iterator it = CurSceneCharactersA.begin(), end = CurSceneCharactersA.end(); it != end; ++it) {
        if (arActor.GetHandle().uiHandle == it->hRefr.uiHandle) {
            it->Sources.push_back(apSource);
            bhkCharacterController* pController = arActor.GetCharController();
            if (pController) {
                it->uiCollisionFilterInfo = pController->GetCollisionFilterInfo().sGroup;
                it->uiCharacterState = pController->context.getState();
                pController->uiUnknown300 &= 0xF9FFFFFF;
                pController->uiUnknown304 = 6;
            }
            break;
        }
    }
}
}   // namespace f4m_14080f830
