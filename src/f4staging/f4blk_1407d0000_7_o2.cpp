// src/f4staging/f4blk_1407d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray_inst.h"

// @f4 0x1407d77f0
namespace f4m_1407d77f0 {
void FUN_1407d7b70();

void FUN_1407d77f0(void)
{
    FUN_1407d7b70();
    return;
}
}   // namespace f4m_1407d77f0

// @f4 0x1407d7800
namespace f4m_1407d7800 {
void FUN_141b10d00(BSTArrayBase* pArray);
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);

extern const char DAT_1437187b8[];

class TESWaterForm;
class hknpBodyId;
namespace BSCurrent { class ActionArray; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};

class bhkNPCollisionObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        IncRef(pObject);
    }

    static void IncRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->IncRefCount();
    }

    T* m_pObject;
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class Entry>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase()
        : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)DAT_1437187b8), pEntries(0)
    {
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

template <class Key>
class BSTSet
{
public:
    struct Entry
    {
        Key key;
        Entry* pNext;
    };

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;
};

namespace BGSWaterCollisionManager {

class RefInWater;

class BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);
    virtual ~BGSWaterUpdateI();

    unsigned int uiFlags;                        // 0c
    BSTArray<RefInWater*> ObjectA;               // 10
    BGSWaterUpdateI* pNext;                      // 28
    TESWaterForm* pWaterType;                    // 30
    BSCurrent::ActionArray* pCurrents;           // 38
    NiPointer<bhkNPCollisionObject> spColObj;    // 40
    BSTSet<hknpBodyId*> RemovePostUpdate;        // 48
};

extern BGSWaterUpdateI* DAT_145a57a30;

// src: PC_PDB_2019 0x1407d7800
BGSWaterUpdateI::BGSWaterUpdateI(bhkNPCollisionObject* apColObj)
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(apColObj)
{
    BGSWaterUpdateI* pHead = DAT_145a57a30;
    bool bFound = false;
    for (BGSWaterUpdateI* p = pHead; p && !bFound; )
    {
        if (p == this)
            bFound = true;
        else
            p = p->pNext;
    }
    if (!bFound)
    {
        pNext = pHead;
        DAT_145a57a30 = this;
    }
}

}
}   // namespace f4m_1407d7800

// @f4 0x1407d78d0
namespace f4m_1407d78d0 {
class TESWaterForm;
namespace BSCurrent {
class ActionArray;
}

class BSIntrusiveRefCounted {  // src: PC_PDB_2019 0x1407d78d0
protected:
    uint32_t refCount;
};

class bhkNPCollisionObject {  // src: PC_PDB_2019 0x1407d78d0
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();  // src: reasoned name from the final reference release

    long refCount;
};

template <class T>
struct NiPointer {  // src: PC_PDB_2019 0x1407d78d0
    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    T* pointer;
};

void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: PC_PDB_2019 0x1407d78d0
    struct Iterator {  // src: reasoned name for the array iterator
        explicit Iterator(T* item) : entry(item) {}

        T* entry;

        T& operator*() const { return *entry; }
        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        Iterator& operator++()
        {
            ++entry;
            return *this;
        }
    };

    Iterator Begin() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data));
    }

    Iterator End() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data) + base.size);
    }

    template <class Visitor>
    void ForEach(const Visitor& visitor) const
    {
        Iterator entry = Begin();
        Iterator& cursor = *std::addressof(entry);
        Iterator end = End();
        for (; cursor != end; ++cursor) {
            if (visitor(*cursor) != 1) {
                break;
            }
        }
    }

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};

struct hknpBodyId {  // src: PC_PDB_2019 0x1407d78d0
    uint32_t value;
};

template <class T>
struct BSTScatterTableBase {  // src: PC_PDB_2019 0x1407d78d0
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const T* sentinel;
    void* entries;
    void* allocator;
};

void FUN_140639f50(BSTScatterTableBase<hknpBodyId>*);

template <class T>
struct BSTSet {  // src: PC_PDB_2019 0x1407d78d0
    const void* emptyEntry;
    BSTScatterTableBase<T> table;
};

class BGSWaterCollisionManager {  // src: PC_PDB_2019 0x1407d78d0
public:
    class RefInWater;

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();

    protected:
        virtual void ResetAllWaterRefData() const;

        uint32_t uiFlags;
        BSTArray<RefInWater*> ObjectA;
        BGSWaterUpdateI* pNext;
        TESWaterForm* pWaterType;
        BSCurrent::ActionArray* pCurrents;
        NiPointer<bhkNPCollisionObject> spColObj;
        BSTSet<hknpBodyId> RemovePostUpdate;
    };
};

struct WaterRefVisitor {  // src: reasoned name for the array visitation callback
    int operator()(BGSWaterCollisionManager::RefInWater* ref) const;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* DAT_145a57a30;
int FUN_1407d9390(const WaterRefVisitor*, BGSWaterCollisionManager::RefInWater*);

inline int WaterRefVisitor::operator()(BGSWaterCollisionManager::RefInWater* ref) const
{
    return FUN_1407d9390(this, ref);
}

// src: PC_PDB_2019 0x1407d78d0
BGSWaterCollisionManager::BGSWaterUpdateI::~BGSWaterUpdateI()
{
    ResetAllWaterRefData();

    BGSWaterUpdateI* previous = nullptr;
    for (BGSWaterUpdateI* update = DAT_145a57a30; update; update = update->pNext) {
        if (update == this) {
            if (previous) {
                previous->pNext = pNext;
            } else {
                DAT_145a57a30 = pNext;
            }
            pNext = nullptr;
            break;
        }
        previous = update;
    }

    {
        WaterRefVisitor visitor;
        ObjectA.ForEach(visitor);
    }

    FUN_140639f50(&RemovePostUpdate.table);
    spColObj.Release();
    ObjectA.Clear();
    FUN_141b10fc0(&ObjectA.base);
    FUN_141b11250(&ObjectA.allocator);
}
}   // namespace f4m_1407d78d0

// @f4 0x1407d79e0
namespace f4m_1407d79e0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407d79e0() {}
}   // namespace f4m_1407d79e0

// @f4 0x1407d79f0
namespace f4m_1407d79f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void FUN_1407d79f0(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_1407d79f0

// @f4 0x1407d7a00
namespace f4m_1407d7a00 {
// Reasoned: flag 1 at 0x0c; turning it on also notifies (virtual 0x28).
class FUN_1407d7a00_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual void OnEnabled(); // 0x28

    void FUN_1407d7a00(bool on);

    uint32_t unk08;
    uint32_t flags; // 0x0c
};

void FUN_1407d7a00_Object::FUN_1407d7a00(bool on)
{
    if (on)
    {
        flags |= 1;
        OnEnabled();
    }
    else
        flags &= ~1u;
}
}   // namespace f4m_1407d7a00

// @f4 0x1407d7a20
namespace f4m_1407d7a20 {
struct Data_1407d7a20
{
    uint8_t unk00[0x6c];
    int32_t index; // 0x6c, -1 when unset
};

Data_1407d7a20* FUN_141d7f660(void* source);

struct Object_1407d7a20
{
    bool FUN_1407d7a20();

    uint8_t unk00[0xc];
    uint8_t flags;  // 0x0c
    uint8_t unk0D[0x33];
    void*   source; // 0x40
};

bool Object_1407d7a20::FUN_1407d7a20()
{
    return !(flags & 1) && FUN_141d7f660(source) && FUN_141d7f660(source)->index + 1 != 0;
}
}   // namespace f4m_1407d7a20

// @f4 0x1407d7a70
namespace f4m_1407d7a70 {
extern void* DAT_145a57a30;

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        uint32_t uiFlags;
        uint8_t pad14[4];
        uint8_t ObjectA[24];
        BGSWaterUpdateI* pNext;
        void* pWaterType;
        void* pCurrents;
        uint8_t spColObj[8];
        uint8_t RemovePostUpdate[48];

        void RemoveFromList();
    };
};

// src: PC_PDB_2019 0x1407d7a70
void BGSWaterCollisionManager::BGSWaterUpdateI::RemoveFromList()
{
    BGSWaterUpdateI* prev = nullptr;
    BGSWaterUpdateI* cur = (BGSWaterUpdateI*)DAT_145a57a30;
    while (cur)
    {
        if (cur == this)
        {
            BGSWaterUpdateI* next = pNext;
            if (prev)
                prev->pNext = next;
            else
                DAT_145a57a30 = next;
            pNext = nullptr;
            return;
        }
        prev = cur;
        cur = cur->pNext;
    }
}
}   // namespace f4m_1407d7a70

// @f4 0x1407d7ac0
namespace f4m_1407d7ac0 {
// The data object: a qword at 0x00 and a count/index dword at 0x20.
struct Data {
    uint64_t field00;  // 0x00
    uint64_t field08;  // 0x08
    uint64_t field10;  // 0x10
    uint64_t field18;  // 0x18
    uint32_t index20;  // 0x20
};

// The item: a qword, two dwords at 0x08 and a kind byte at 0x11.
struct Entry {
    uint64_t field00;    // 0x00
    uint32_t values[2];  // 0x08
    uint8_t field10;     // 0x10
    uint8_t mode;        // 0x11
};

void FUN_1407d7f90(void* self, uint32_t value, uint64_t ptr);
void FUN_1407d8230(void* self, uint32_t value, uint64_t ptr);

void FUN_1407d7ac0(void* self, Data* data, Entry* entry)
{
    if (entry->mode == 0) {
        FUN_1407d7f90(self, entry->values[1 - data->index20], data->field00);
    } else if (entry->mode == 1) {
        FUN_1407d8230(self, entry->values[1 - data->index20], data->field00);
    }
}
}   // namespace f4m_1407d7ac0

// @f4 0x1407d7b10
namespace f4m_1407d7b10 {
extern "C" void* DAT_145a57a30;

struct Node_1407d6c80 {
    void** vtable;
    uint32_t unk08;
    uint32_t flags;
    uint8_t unk10[0x18];
    Node_1407d6c80* next;
};

extern "C" void FUN_1407d7b10(uint8_t flag)
{
    Node_1407d6c80* node = static_cast<Node_1407d6c80*>(DAT_145a57a30);
    if (node != nullptr) {
        do {
            if (flag == 0) {
                void** vt = node->vtable;
                node->flags |= 1;
                typedef void (*Fn)(Node_1407d6c80*);
                reinterpret_cast<Fn>(vt[5])(node);
            } else {
                node->flags &= 0xFFFFFFFE;
            }
            node = node->next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1407d7b10

// @f4 0x1407d7b70
namespace f4m_1407d7b70 {
// src: PC_PDB_2019 0x1407d7b70

struct BGSWaterCollisionManager {
    struct BGSWaterUpdateI {
        static void UpdateAll(float afDeltaTime);
    };
};


struct Entry_1407d7b70 {
    uint64_t unk00;  
    void* unk08;     
};

struct Node_1407d7b70 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20(float value) = 0;
    virtual void unk28() = 0;

    uint64_t data08;        
    uint64_t data10;        
    uint64_t data18;        
    uint64_t data20;        
    Node_1407d7b70* next;   
};

struct State_1407d7b70 {
    uint64_t unk000;  
    uint64_t unk008;  
    uint64_t unk010;  
    uint64_t unk018;  
    uint64_t unk020;  
    uint64_t unk028;  
    uint64_t unk030;  
    uint64_t unk038;  
    uint64_t unk040;  
    uint64_t unk048;  
    uint64_t unk050;  
    uint64_t unk058;  
    uint64_t unk060;  
    uint64_t unk068;  
    uint64_t unk070;  
    uint64_t unk078;  
    uint64_t unk080;  
    uint64_t unk088;  
    uint64_t unk090;  
    uint64_t unk098;  
    uint64_t unk0a0;  
    uint64_t unk0a8;  
    uint64_t unk0b0;  
    uint64_t unk0b8;  
    uint64_t unk0c0;  
    uint64_t unk0c8;  
    __m128 unk0d0;    
};

extern uint32_t DAT_14374a1c4;
extern uint32_t DAT_14374a1c8;
extern uint32_t DAT_14374a1cc;
extern Entry_1407d7b70* DAT_14374a1e0;
extern float DAT_14372b448;
extern float DAT_145a57a48;
extern float DAT_145a57a3c;
extern float DAT_145a57a38;
extern __m128 DAT_145a57a80;
extern __m128 DAT_142c49380;
extern __m128 DAT_145a57a60;
extern State_1407d7b70* DAT_145aa4388;
extern Node_1407d7b70* DAT_145a57a30;

void FUN_14063a6a0(Entry_1407d7b70* entry, Entry_1407d7b70* other);

void BGSWaterCollisionManager::BGSWaterUpdateI::UpdateAll(float value)
{
    Entry_1407d7b70* entries = DAT_14374a1e0;
    if (entries != 0) {
        uint32_t remaining = DAT_14374a1c4;
        while (remaining--) {
            if (entries->unk08 != 0) {
                FUN_14063a6a0(entries, entries);
                entries->unk08 = 0;
            }
            ++entries;
        }
    } else {
        DAT_14374a1c4 = 0;
    }

    DAT_14374a1c8 = DAT_14374a1c4;
    DAT_14374a1cc = DAT_14374a1c4;

    State_1407d7b70* pState = DAT_145aa4388;
    float scale = DAT_14372b448;
    float lod = scale * scale * DAT_145a57a48;
    __m128 vec = _mm_mul_ps(pState->unk0d0, DAT_145a57a80);
    DAT_145a57a60 = _mm_and_ps(vec, DAT_142c49380);
    DAT_145a57a3c = lod;
    DAT_145a57a38 = DAT_145a57a38 - value;

    Node_1407d7b70* node = DAT_145a57a30;
    while (node != 0) {
        if (node->unk18())
            node->unk28();
        node = node->next;
    }

    node = DAT_145a57a30;
    while (node != 0) {
        if (node->unk18())
            node->unk20(value);
        node = node->next;
    }
}
}   // namespace f4m_1407d7b70

// @f4 0x1407d7cb0
namespace f4m_1407d7cb0 {
class DispatchInterface1407d7cb0_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407d7cb0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_145a57a30;

void FUN_1407d7cb0()
{
    const uint64_t value61 = DAT_145a57a30;
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value61;
        for (;;) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(loopValue1);
            const uint64_t callResult241 = reinterpret_cast<DispatchInterface1407d7cb0_18*>(loopValue1)->Invoke();
            if (!(static_cast<uint8_t>(callResult241) == 0)) {
                const uint64_t value311 = *reinterpret_cast<const uint64_t*>(loopValue1);
                reinterpret_cast<DispatchInterface1407d7cb0_25*>(loopValue1)->Invoke();
            }
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x28);
            loopValue1 = value401;
            if (loopValue1 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1407d7cb0

// @f4 0x1407d7d30
namespace f4m_1407d7d30 {
class TESObjectCELL;
class TESWaterForm;
class hknpBSWorld;

struct hknpBodyId {
    unsigned int uiSerialAndIndex;
};

namespace BSCurrent {
    class ActionArray;
}

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTScatterTableDefaultHashPolicy;

extern void FUN_14063a6a0(const hknpBodyId &arKey, const hknpBodyId &arValue) throw();

template <class Key, class HashPolicy> class BSTSet {
public:
    struct Entry {
        Key kKey;
        Entry *pNext;
    };

    static bool AtOccupiedOrEnd(const Entry *apEntry, const Entry *apLast) { return apEntry >= apLast || apEntry->pNext; }

    class iterator {
    public:
        iterator(Entry *apEntry, Entry *apLast) : pCurrent(apEntry), pLast(apLast) {}
        Key operator*() const { return pCurrent->kKey; }
        void operator++() {
            do {
                ++pCurrent;
            } while (pCurrent < pLast && !pCurrent->pNext);
        }
        bool operator!=(const iterator &arRight) const { return pCurrent != arRight.pCurrent; }

    private:
        Entry *pCurrent;
        Entry *pLast;
    };

    iterator begin() {
        Entry *pentry = 0;
        Entry *plast = 0;
        if (pTable) {
            plast = pTable + uiSize;
            pentry = pTable;
            while (!AtOccupiedOrEnd(pentry, plast))
                ++pentry;
        }
        return iterator(pentry, plast);
    }

    iterator end() {
        Entry *plast = pTable ? pTable + uiSize : 0;
        return iterator(plast, plast);
    }

    template <class Functor> void ForEach(Functor aFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::kContinue;
        for (iterator it = begin(), last = end(); it != last && eresult == BSContainer::kContinue; ++it)
            eresult = aFunctor(*it);
    }

    void clear() {
        if (pTable) {
            Entry *pentry = pTable;
            unsigned int uicount = uiSize;
            while (uicount--) {
                if (pentry->pNext) {
                    FUN_14063a6a0(pentry->kKey, pentry->kKey);
                    pentry->pNext = 0;
                }
                ++pentry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char cPolicy[12];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pTerminator;
    void *pAllocator;
    Entry *pTable;
};

class bhkWorld {
public:
    char cData[0x60];
    hknpBSWorld *spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld *GetbhkWorld() const throw();
};

class TES {
public:
    TESObjectCELL *GetCurrentCell() throw();
};

extern TES *DAT_145aa4288;

namespace BGSWaterCollisionManager {
    class RefInWater {
    public:
        bool Update(float afDeltaTime, float afWaterHeight, TESWaterForm *apWaterType, const BSCurrent::ActionArray *apCurrents,
                    bool abSwimmable, BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> &arBodyToRemoveSet) const throw();
    };

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();
        virtual float GetWaterHeight() const;
        virtual void RefreshCameraInWater();
        virtual bool IsEnabled() const;

    protected:
        virtual void Update(float afDeltaTime);
        virtual void ResetAllWaterRefData() const;
        virtual bool GetIsSwimmable() const;
        bool Remove(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld) throw();

    public:
        unsigned int uiFlags;
        BSTArray<RefInWater *, BSTArrayHeapAllocator> ObjectA;
        BGSWaterUpdateI *pNext;
        TESWaterForm *pWaterType;
        BSCurrent::ActionArray *pCurrents;
        void *spColObj;
        BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> RemovePostUpdate;
    };
}

// src: PC_PDB_2019 0x1407d7d30
void BGSWaterCollisionManager::BGSWaterUpdateI::Update(float afDeltaTime)
{
    float fwaterHeight = GetWaterHeight();
    unsigned int uicount = ObjectA.size;
    for (unsigned int i = 0; i < uicount; ++i) {
        RefInWater *pref = static_cast<RefInWater **>(ObjectA.data)[i];
        TESWaterForm *pwater = pWaterType;
        pref->Update(afDeltaTime, fwaterHeight, pwater, pCurrents, GetIsSwimmable(), RemovePostUpdate);
    }
    TESObjectCELL *pcell = DAT_145aa4288->GetCurrentCell();
    hknpBSWorld *pworld = pcell ? pcell->GetbhkWorld()->spWorldNP : 0;
    RemovePostUpdate.ForEach([&](hknpBodyId aBodyId) -> BSContainer::ForEachResult {
        Remove(aBodyId, pworld);
        return BSContainer::kContinue;
    });
    RemovePostUpdate.clear();
}
}   // namespace f4m_1407d7d30

// @f4 0x1407d7f80
namespace f4m_1407d7f80 {
// Returns a fixed byte-sized constant.
unsigned char FUN_1407d7f80() { return 1; }
}   // namespace f4m_1407d7f80
