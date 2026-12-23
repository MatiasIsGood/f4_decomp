// src/f4staging/f4blk_141ad0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x141ad11a0
namespace f4m_141ad11a0 {
class BSGameSound
{
public:
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Unk02() {}
    virtual void Unk03() {}
    virtual void Unk04() {}
    virtual void Unk05() {}
    virtual void Unk06() {}
    virtual void Unk07() {}
    virtual void Unk08() {}
    virtual void Unk09() {}
    virtual bool Unk10() { return false; }
    virtual void Unk11() {}
    virtual void Unk12() {}
    virtual void Unk13() {}

    char pad08[0x98 - 8];
    unsigned int flags;
};

class BSAudioManager
{
protected:
    // src: PC_PDB_2019 0x141ad11a0
    bool UpdateSound(BSGameSound& sound);
};

extern "C" void FUN_141ad39d0(BSGameSound* sound, bool stop);
extern "C" void FUN_141ad2700(BSAudioManager* manager, BSGameSound* sound);
extern "C" void FUN_141ad12d0(BSAudioManager* manager, BSGameSound& sound);
extern "C" bool FUN_141ae54a0(const BSGameSound* sound);

struct TLSValueScope
{
    __forceinline TLSValueScope(unsigned int value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    unsigned int previous;
};

// src: PC_PDB_2019 0x141ad11a0
bool BSAudioManager::UpdateSound(BSGameSound& sound)
{
    TLSValueScope scope(0x2f);

    bool result = true;
    unsigned int flags = sound.flags;
    unsigned char bit3 = (unsigned char)(flags >> 3);
    if (!(result & (bool)(bit3 & 1))) {
        FUN_141ad39d0(&sound, false);
        result = false;
    } else {
        unsigned char bit2 = (unsigned char)(flags >> 2);
        if ((bit2 & 1) != 0) {
            unsigned char bit4 = (unsigned char)(flags >> 4);
            if ((bit4 & 1) == 0) {
                FUN_141ad39d0(&sound, true);
                FUN_141ad2700(this, &sound);
                if (sound.Unk10())
                    FUN_141ad12d0(this, sound);
            } else {
                sound.Unk13();
                if (FUN_141ae54a0(&sound))
                    sound.flags |= 0x400;
                unsigned int fresh = sound.flags;
                if (((unsigned char)(fresh >> 10) & 1) != 0) {
                    if ((fresh & 1) == 0) {
                        if (((unsigned char)(fresh >> 16) & 1) == 0) {
                            unsigned char bit17 = (unsigned char)(fresh >> 17);
                            result = (bit17 & 1) ? result : 0;
                        }
                    }
                }            }
        }
    }

    DAT_146a8c9c0 = scope.previous;
    return result;
}
}   // namespace f4m_141ad11a0

// @f4 0x141ad12d0
namespace f4m_141ad12d0 {
extern "C" void FUN_141aee690(uint64_t* a, uint64_t* b);
extern "C" void* FUN_141aee570(void* self);
extern "C" void FUN_141aee560(void* self);
extern "C" int FUN_141ace260(void* self, void* item);
extern "C" void FUN_141ad1f60(void* self, void* item);

struct Cls_141ad12d0 {
    uint8_t unk00[0x58];
    uint64_t unk58;
    uint64_t unk60;
};

extern "C" void FUN_141ad12d0(Cls_141ad12d0* self, Cls_141ad12d0* other)
{
    uint64_t* p = &other->unk58;
    if (p[0] != 0 || p[1] != 0) {
        uint64_t pair[2];
        pair[0] = 0;
        pair[1] = 0;
        FUN_141aee690(p, pair);
        while (pair[0] != 0 || pair[1] != 0) {
            void* item = FUN_141aee570(pair);
            if (FUN_141ace260(self, item) == 0) {
                FUN_141ad1f60(self, item);
            }
        }
        FUN_141aee560(pair);
    }
    void** vtbl = *reinterpret_cast<void***>(other);
    reinterpret_cast<void(*)(Cls_141ad12d0*)>(vtbl[0xd])(other);
}
}   // namespace f4m_141ad12d0

// @f4 0x141ad1b80
namespace f4m_141ad1b80 {
struct RefObject_141ad1b80
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

struct RefHolder_141ad1b80
{
    RefObject_141ad1b80* object; 
};

struct ScatterTable_141ad1b80
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    void* unk20;                 
};

struct AudioManager_141ad1b80
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    ScatterTable_141ad1b80 movingTable; 
};

static inline void release_ref_141ad1b80(RefObject_141ad1b80* object)
{
    if (object != 0)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk08();
    }
}

void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);
bool FUN_141ad5e80(ScatterTable_141ad1b80* table, void* tableData, uint32_t crc, const uint32_t& key, RefObject_141ad1b80** outputSlot);
bool FUN_141ba5830(const RefHolder_141ad1b80& holder);


// src: PC_PDB_2019 0x141ad1b80
void FUN_141ad1b80(AudioManager_141ad1b80* manager, uint32_t auiID)
{
    ScatterTable_141ad1b80* table = &manager->movingTable;
    uint32_t crc;
    RefObject_141ad1b80* output = 0;
    RefHolder_141ad1b80 holder;

    FUN_141b107a0(crc, auiID, 0);

    RefObject_141ad1b80** outputSlot = &output;

    if (FUN_141ad5e80(table, table->unk20, crc, auiID, (RefObject_141ad1b80 **)(&outputSlot)))
    {
        holder.object = output;
        if (output != 0)
            _InterlockedIncrement(&output->refCount);

        FUN_141ba5830(holder);
        release_ref_141ad1b80(holder.object);

        if (output != 0)
        {
            RefObject_141ad1b80* previous = output;
            output = 0;
            release_ref_141ad1b80(previous);
        }
    }

    release_ref_141ad1b80(output);
}
}   // namespace f4m_141ad1b80

// @f4 0x141ad1c60
namespace f4m_141ad1c60 {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class SoundMessageList;
class SoundMessageStack;
class BSGameSound;
class BSSoundInfo;

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    struct iterator
    {
        Entry* pCur;
        Entry* pEnd;

        iterator() : pCur(0), pEnd(0) {}
        explicit iterator(Entry* apEnd) : pCur(apEnd), pEnd(apEnd) {}

        void operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
        }

        bool Done() const { return pCur >= pEnd || pCur->pNext; }

        bool operator!=(const iterator& arOther) const
        {
            return pCur != arOther.pCur;
        }
    };

    iterator begin()
    {
        iterator it;
        if (pTable)
        {
            it.pCur = pTable;
            it.pEnd = pTable + uiSize;
            while (!it.Done())
                ++it.pCur;
        }
        return it;
    }

    iterator end()
    {
        iterator it;
        if (pTable)
        {
            it.pCur = pTable + uiSize;
            it.pEnd = pTable + uiSize;
        }
        return it;
    }

    uint64_t uiTraits;
    uint32_t uiAlign;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;
    Entry* pTable;
};

class BSSoundMessage
{
public:
    union
    {
        float vector3[3];
        unsigned short curve[5];
    };
    int64_t iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

extern "C" BSContainer::ForEachResult FUN_141ad52d0(void* apFunctor, uint32_t auiKey, NiPointer<NiAVObject>& arValue);

class BSAudioManager
{
protected:
    void HandleStopMovingSoundOnTarget(BSSoundMessage* apMsg);

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject> > MovingRefrMap;
};

namespace
{
    struct StopMovingSoundFunctor
    {
        NiPointer<NiAVObject>* pTarget;
        BSAudioManager* pManager;
        uint32_t* pFadeTime;

        BSContainer::ForEachResult operator()(uint32_t auiKey, NiPointer<NiAVObject>& arValue)
        {
            return FUN_141ad52d0(this, auiKey, arValue);
        }
    };
}

// src: PC_PDB_2019 0x141ad1c60
void BSAudioManager::HandleStopMovingSoundOnTarget(BSSoundMessage* apMsg)
{
    NiPointer<NiAVObject> spTarget = apMsg->spData;
    uint32_t uiFadeTime = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apMsg->pData));
    if (spTarget)
    {
        StopMovingSoundFunctor functor;
        functor.pTarget = &spTarget;
        functor.pManager = this;
        functor.pFadeTime = &uiFadeTime;
        BSTHashMap<unsigned int, NiPointer<NiAVObject> >::iterator it = MovingRefrMap.begin();
        BSTHashMap<unsigned int, NiPointer<NiAVObject> >::iterator itEnd = MovingRefrMap.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            eResult = functor(it.pCur->key, it.pCur->value);
        }
    }
}
}   // namespace f4m_141ad1c60

// @f4 0x141ad1d70
namespace f4m_141ad1d70 {
// Inside the thread's memory context 0x2f: when the system in DAT_145b0d210 has its +8 entry, the part at +0x90 is
// told about this object (FUN_141ad65d0, object passed by reference). Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141ad1d70
{
    MemoryContextScope141ad1d70(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope141ad1d70() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct System141ad1d70
{
    void* unk00;   // 00
    void* entry;   // 08
};

extern System141ad1d70* DAT_145b0d210;

struct Owner141ad1d70;

struct Part141ad1d70
{
    void FUN_141ad65d0(Owner141ad1d70* const& owner) throw();
};

struct Owner141ad1d70
{
    void Run();

    char unk00[0x90];
    Part141ad1d70 part;   // 90
};

void Owner141ad1d70::Run()
{
    MemoryContextScope141ad1d70 scope(0x2f);
    if (DAT_145b0d210->entry)
        part.FUN_141ad65d0(this);
}
}   // namespace f4m_141ad1d70

// @f4 0x141ad1de0
namespace f4m_141ad1de0 {
// Stand-in for the array-like member at offset 0x178 of the owner.
struct OwnerArray {
    void* data;
    uint32_t count;
    uint32_t reserved;
};

// Stand-in for the object referenced by the field at offset 0x70 of Subject.
// The call in the target uses vtable slot 8 (offset 0x40).  src: vtable layout
struct SubObject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual bool shouldNotify() = 0;
};

// The second argument of the target.  vtable slot 14 (offset 0x70) is invoked.
// src: call site / vtable layout
struct Subject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void onUpdate() = 0;

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    SubObject* sub;          // +0x70
    uint64_t unk78, unk80, unk88, unk90;
    uint32_t flags;          // +0x98
    uint32_t unk9c;
    uint32_t unka0;
    float weight;            // +0xa4
};

// The owner (`this`) of the target.  src: member offset 0x178
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    OwnerArray entries;      // +0x178
};

// External routines, by address.
void FUN_141aef530(Subject* subject, float weight);
bool FUN_141ac9120(OwnerArray* entries, Subject* subject);
void FUN_141aef780(Subject* subject);
void FUN_141aef440(Subject* subject);
void FUN_141aef450(Subject* subject, bool flag);

void FUN_141ad1de0(Owner* self, Subject* subject) {
    FUN_141aef530(subject, subject->weight);
    if (!FUN_141ac9120(&self->entries, subject)) {
        FUN_141aef780(subject);
        subject->onUpdate();
        FUN_141aef440(subject);
        if (subject->sub && subject->sub->shouldNotify()) {
            FUN_141aef450(subject, true);
        }
    }
    subject->flags |= 0x100;
}
}   // namespace f4m_141ad1de0

// @f4 0x141ad1e70
namespace f4m_141ad1e70 {
bool FUN_141ac96b0(void* list);

class Sound_141ad1e70 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15(unsigned int value);
};

struct Owner_141ad1e70 {
    char unk000[0x178];
    char list[8];  // 178
};

// src: reasoned; passes the value to slot 15 of the sound unless FUN_141ac96b0 holds for the +0x178 list. Name unknown.
void FUN_141ad1e70(Owner_141ad1e70* owner, Sound_141ad1e70* sound, unsigned int value)
{
    if (!FUN_141ac96b0(owner->list)) {
        sound->Slot15(value);
    }
}
}   // namespace f4m_141ad1e70

// @f4 0x141ad1f60
namespace f4m_141ad1f60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141ad1f60
{
    explicit ScopedMemoryContext_141ad1f60(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141ad1f60() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct RefCounted_141ad1f60;

struct Flags_141ad1f60
{
    uint32_t value : 31;
    uint32_t flag : 1;
};

extern char DAT_145b0d2a0[12];
extern uint64_t DAT_145b0d2b0;
extern uint64_t DAT_145b0d2b8;
extern RefCounted_141ad1f60* DAT_145b0d2c0;
extern uint32_t DAT_145b0d2d8;

extern BSSpinLock DAT_145b0d300;

extern Flags_141ad1f60 DAT_145b0d2dc;

struct Settings_141ad1f60
{
    char data[12];                  // 0x00
    char pad0c[4];
    uint64_t field10;               // 0x10
    uint64_t field18;               // 0x18
    RefCounted_141ad1f60* object;   // 0x20
    char pad28[0x10];
    uint32_t field38;               // 0x38
    Flags_141ad1f60 flags;          // 0x3c

    void FUN_141aeabc0(RefCounted_141ad1f60** source) throw();
    void SetDefaults()
    {
        flags.value = DAT_145b0d2dc.value;
        flags.flag = DAT_145b0d2dc.flag;
        field38 = DAT_145b0d2d8;
        field10 = DAT_145b0d2b0;
        field18 = DAT_145b0d2b8;
        FUN_141aeabc0(&DAT_145b0d2c0);
    }
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

void FUN_141aee7d0(void* list, Settings_141ad1f60** settings) throw();

struct Manager_141ad1f60
{
    char pad00[0x18];
    void* list;     // 0x18

    void FUN_141ad1f60(Settings_141ad1f60* settings);
};

void Manager_141ad1f60::FUN_141ad1f60(Settings_141ad1f60* settings)
{
    ScopedMemoryContext_141ad1f60 memoryContext(0x2e);
    Settings_141ad1f60* target = settings;
    target->SetDefaults();
    memcpy_s(target->data, sizeof(target->data), DAT_145b0d2a0, sizeof(DAT_145b0d2a0));
    FUN_1400244d0(&DAT_145b0d300, 0);
    FUN_141aee7d0(list, &settings);
    DAT_145b0d300.Unlock();
}
}   // namespace f4m_141ad1f60
