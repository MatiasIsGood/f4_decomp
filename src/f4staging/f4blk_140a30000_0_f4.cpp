// src/f4staging/f4blk_140a30000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>

// @f4 0x140a30ae0
namespace f4m_140a30ae0 {
class BSFixedString {const char* data;public:~BSFixedString();};
typedef BSFixedString HUDModeType;
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
template<class T,class Allocator> class BSTArray {
 Allocator allocator;BSTArrayBase base;
public:~BSTArray() {
  T* p=static_cast<T*>(allocator.data);
  if(p) {unsigned int count=base.size;if(count) {size_t remaining=count;do {p->~T();++p;}while(--remaining);}allocator.Deallocate();base.size=0;}
  FUN_141b10fc0(&base);FUN_141b11250(&allocator);
 }
};
class HUDModes {BSTArray<HUDModeType,BSTArrayHeapAllocator> ValidHUDModesA;int ePowerArmorHUDVisibilityRule;bool bCanBeVisible;};
struct HUDModeEvent;
class ExplosiveIndicatorResultEvent;
template<class T> class BSTEventSink {public:virtual ~BSTEventSink(){};};
template<class T> class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T> class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;
template<class T> class BSTValueEventSource {unsigned char storage[40];public:virtual ~BSTValueEventSource();};
class HUDExplosivesDataModel:public BSTEventSink<HUDModeEvent> {
 BSTValueEventSource<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicators;
 HUDModes ValidHUDModes;
public:virtual ~HUDExplosivesDataModel();
};
// src: PC_PDB_2019 0x140a30ae0
HUDExplosivesDataModel::~HUDExplosivesDataModel() {
 if(DAT_145a60e70) DAT_145a60e70->source.UnregisterSink(this);
}

}   // namespace f4m_140a30ae0

// @f4 0x140a30ba0
namespace f4m_140a30ba0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* array);
extern void FUN_141b10fc0(BSTArrayBase* array);
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct HUDExplosiveIndicatorData;  // src: PC_PDB_2019 0x140a318f0

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        explicit const_iterator(const T* item) : item(item) {}
        const T& operator*() const { return *item; }
        bool operator!=(const T* rhs) const { return item != rhs; }
        const_iterator& operator++() {
            ++item;
            return *this;
        }

    private:
        const T* item;
    };

    const_iterator begin() const {
        const T* first = 0;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return const_iterator(first);
    }

    const T* end() const {
        if (!size) {
            return 0;
        }
        return static_cast<const T*>(data) + size;
    }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;
};

typedef BSTArray<HUDExplosiveIndicatorData> IndicatorArray;
extern void FUN_140a32570(void* value, const IndicatorArray& data);

template <class T, class U>
struct ArrayEqualFunctor {};

template <class T, class Predicate, class Allocator, class OtherAllocator>
bool CompareArrays(const BSTArray<T, Allocator>& lhs, const BSTArray<T, OtherAllocator>& rhs,
                   const Predicate& equal);

struct HUDModeEvent;
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class HUDModeType;
struct HUDModes {
    BSTArray<HUDModeType> modes;
    uint32_t allowedModeFlags;
    bool visible;
};

class ExplosiveIndicatorResultEvent;
template <class Event>
class BSTValueRequestEvent;

// src: PC_PDB_2019 0x140a34570
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return hasValue; }

    bool SetValueIfDifferent(const T& source) {
        const bool hadValue = HasValue();
        const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData> equal;
        const bool different = !Equals(source, hadValue, equal);
        if (different) {
            if (hadValue) {
                source.CopyTo(Value());
            } else {
                FUN_140a32570(&valueStorage, source);
                hasValue = true;
            }
        }
        return different;
    }

private:
    bool Equals(const T& source, bool hadValue,
                const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>& equal) {
        return hadValue && CompareArrays(source, Value(), equal);
    }

    T& Value() { return *reinterpret_cast<T*>(&valueStorage); }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type valueStorage;
    bool hasValue;
};

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    void BroadcastEvent();
    void ClearValue();

    bool HasValue() {
        BSSpinLock* lock = &valueLock;
        lock->Lock();
        bool hasValue = currentValue.HasValue();
        if (lock) {
            lock->Unlock();
        }
        return hasValue;
    }

    void SetValueIfDifferent(const IndicatorArray& value) {
        BSSpinLock* lock = &valueLock;
        lock->Lock();
        if (currentValue.SetValueIfDifferent(value)) {
            BroadcastEvent();
        }
        if (lock) {
            lock->Unlock();
        }
    }

private:
    BSTOptional<IndicatorArray> currentValue;
    BSSpinLock valueLock;
};

class HUDExplosivesDataModel : public BSTEventSink<HUDModeEvent> {
public:
    void UpdateHUDModel();

    BSTValueEventSource<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicators;
    HUDModes ValidHUDModes;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
class NiAVObject;
class NiNode;
class NiPoint3;
class IAnimationGraphManagerHolder;
class IKeywordFormBase;
class ActorValueOwner;

// src: reasoned from the reference interfaces and the aligned world position.
struct PlayerReference {
    void* formInterface;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    void* editorData;
    void* handleInterface;
    uint64_t handleRefCount;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    IAnimationGraphManagerHolder* graphHolder;
    IKeywordFormBase* keywordInterface;
    ActorValueOwner* actorValues;
    TESObjectCELL* parentCell;
    TESBoundObject* baseObject;
    ExtraDataList* extraData;
    BGSInventoryList* inventory;
    NiNode* root;
    NiAVObject* thirdPersonModel;
    NiAVObject* firstPersonModel;
    void* animationData;
    void* loadedData;
    void* movementData;
    void* currentProcess;
    NiAVObject* collisionRoot;
    float rotationX;
    float rotationY;
    float rotationZ;
    __m128 location;
};

extern PlayerReference* DAT_145aa4388;

class HandleManager;
template <class Object, class Manager>
class BSPointerHandleManagerInterface;
template <class Interface>
class BSPointerHandleSmartPointer {
public:
    void* pointer;
};

class Projectile {
public:
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
        SmartPointer;

    struct Manager {
        static bool IsProjectileCellAttached(const SmartPointer& projectile);

        void* singletonInterface;
        BSTArray<SmartPointer> activeProjectiles;
        BSTArray<SmartPointer> pendingProjectiles;
        BSTArray<SmartPointer> inactiveProjectiles;
        BSSpinLock projectileLock;
    };
};

extern Projectile::Manager* DAT_1458d32f0;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int writerThread;
    unsigned int lockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct LoadedReferenceEntry;
struct LoadedReferenceTable {
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int freeIndex;
    unsigned int entryCount;
    LoadedReferenceEntry* sentinel;
    LoadedReferenceEntry* entries;
    void* allocator;
};

struct LoadedReferenceMap {
    BSReadWriteLock lock;
    BSSpinLock updateLock;
    LoadedReferenceTable references;
};

// src: reasoned from the loaded reference maps indexed by form type.
struct BGSLoadedReferenceCollection {
    enum FormMapIndex { kExplosiveReferences = 12 };
    LoadedReferenceMap formMaps[kExplosiveReferences + 1];
};

extern BGSLoadedReferenceCollection* DAT_1459d64c8;
extern SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer;
extern SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange;
extern SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage;

// src: reasoned from the projectile and loaded-reference visitors.
struct ProjectileIndicatorVisitor {
    const __m128& playerLocation;
    const float& radiusBuffer;
    const float& playerTheta;
    IndicatorArray& data;
};

struct ReferenceIndicatorVisitor {
    const __m128& playerLocation;
    const float& evalRangeSquared;
    const float& radiusBuffer;
    const float& minDamage;
    const float& playerTheta;
    IndicatorArray& data;
};

struct ReferenceVisitorAdapter {
    ReferenceIndicatorVisitor& visitor;
};

// src: reasoned from the distance comparator passed to the sort routines.
struct IndicatorDistanceLess {
    unsigned char closureStorage;
};

extern unsigned int FUN_140a30ef0(const ProjectileIndicatorVisitor* visitor,
                                  const Projectile::SmartPointer& projectile);
struct ProjectileCursor {
    const BSTArray<Projectile::SmartPointer>::const_iterator& cursor;

    const Projectile::SmartPointer& Get() const { return *cursor; }
};

extern void FUN_140a31ee0(const LoadedReferenceTable* references, ReferenceVisitorAdapter& visitor);
extern unsigned int FUN_140a316d0(IndicatorArray& data, const IndicatorDistanceLess& less,
                                  unsigned int first, unsigned int last);
extern void FUN_140a31860(IndicatorArray& data, const IndicatorDistanceLess& less,
                         unsigned int first, unsigned int last);

// src: PC_PDB_2019 0x140a30ba0
void HUDExplosivesDataModel::UpdateHUDModel() {
    if (ValidHUDModes.visible) {
        IndicatorArray data;
        FUN_141b10fd0(&data);
        FUN_141b10d00(&data);
        float playerTheta = DAT_145aa4388->rotationZ;
        __m128 playerLocation = DAT_145aa4388->location;
        float radiusBuffer = fExplosiveIndicatorRadiusBuffer.uValue.f;
        float minDamage = fExplosiveIndicatorMinDamage.uValue.f;
        {
            ProjectileIndicatorVisitor visitor = {playerLocation, radiusBuffer, playerTheta, data};
            Projectile::Manager* manager = DAT_1458d32f0;
            const BSTArray<Projectile::SmartPointer>& projectiles = manager->activeProjectiles;
            BSAutoLock<BSSpinLock> lock(manager->projectileLock);
            auto cursor = projectiles.begin();
            const ProjectileCursor current = {cursor};
            const auto end = projectiles.end();
            while (cursor != end) {
                if (Projectile::Manager::IsProjectileCellAttached(current.Get()) &&
                    FUN_140a30ef0(&visitor, current.Get()) != 1) {
                    break;
                }
                ++cursor;
            }
        }
        float evalRangeSquared = fExplosiveIndicatorEvalRange.uValue.f * fExplosiveIndicatorEvalRange.uValue.f;
        {
            ReferenceIndicatorVisitor visitor = {playerLocation, evalRangeSquared, radiusBuffer,
                                                 minDamage, playerTheta, data};
            LoadedReferenceMap& explosives = DAT_1459d64c8->formMaps[BGSLoadedReferenceCollection::kExplosiveReferences];
            BSReadWriteLock* lock = &explosives.lock;
            lock->LockForRead();
            ReferenceVisitorAdapter adapter = {visitor};
            FUN_140a31ee0(&explosives.references, adapter);
            if (lock) {
                lock->UnlockRead();
            }
        }

        const IndicatorDistanceLess less = {};
        if (data.size > 1) {
            const unsigned int last = data.size - 1;
            if (last != 0) {
                const unsigned int pivot = FUN_140a316d0(data, less, 0, last);
                if (pivot > 0) {
                    FUN_140a31860(data, less, 0, pivot - 1);
                }
                if (pivot < data.size - 1) {
                    FUN_140a31860(data, less, pivot + 1, last);
                }
            }
        }

        CurrentExplosiveIndicators.SetValueIfDifferent(data);
        if (data.data) {
            data.Deallocate();
            data.size = 0;
        }
        FUN_141b10fc0(&data);
        FUN_141b11250(&data);
    } else if (CurrentExplosiveIndicators.HasValue()) {
        CurrentExplosiveIndicators.ClearValue();
    }
}
}   // namespace f4m_140a30ba0
