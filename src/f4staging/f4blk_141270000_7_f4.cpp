// src/f4staging/f4blk_141270000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141277050
namespace f4m_141277050 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141277050
{
    explicit BSAutoLock_141277050(BSSpinLock* l) throw() : lock(l) { FUN_1400244d0(l, 0); }
    ~BSAutoLock_141277050() throw() { if (lock) lock->Unlock(); }

    BSSpinLock* lock;
};

struct Entry_141277050
{
    uint64_t pad00;
    BSFixedString a;        // 0x08
    BSFixedString b;        // 0x10
    BSFixedString c;        // 0x18
    char pad20[0x20];
};

class Table_141277050
{
public:
    void FUN_141277050();

    char pad00[0x20];
    BSTArrayHeapAllocator allocator;    // 0x20
    uint32_t size;                      // 0x30
    uint32_t pad34;
    int32_t current;                    // 0x38
    uint32_t field3c;                   // 0x3c
    BSSpinLock lock;                    // 0x40
};

void Table_141277050::FUN_141277050()
{
    BSAutoLock_141277050 guard(&lock);
    if (allocator.data)
    {
        Entry_141277050* e = (Entry_141277050*)allocator.data;
        uint32_t n = size;
        if (n)
        {
            uint64_t i = n;
            do
            {
                e->c.~BSFixedString();
                e->b.~BSFixedString();
                e->a.~BSFixedString();
                --i;
                ++e;
            } while (i != 0);
        }
        allocator.Deallocate();
        size = 0;
    }
    current = -1;
    field3c = 0;
}
}   // namespace f4m_141277050

// @f4 0x141277190
namespace f4m_141277190 {
// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

class BGSMessage;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    int32_t eDevice;           // +0x08
    int32_t _DeviceID;         // +0x0c
    int32_t eEventType;        // +0x10
    InputEvent* pNext;         // +0x18
    uint32_t uiTimeCode;       // +0x20
    int32_t eHandled;          // +0x24
};

// src: PC_PDB_2019 (class name)
class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(InputEvent const* apQueueHead) = 0;

    uint32_t uiCurrInputTimeCode;  // +0x08
};

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct ControlsRemappedEvent;
struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (class name)
template <class T, class Buffer>
class BSTSingletonSDM {
public:
    bool unk00;
};

// src: PC_PDB_2019 (class name)
class HelpMessageManager : public BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>,
                           public BSInputEventReceiver,
                           public BSTEventSink<ControlsRemappedEvent> {
public:
    // src: PC_PDB_2019 (class name)
    class Data {
    public:
        const BGSMessage* pMessage;   // +0x00
        BSFixedString UserEvent;      // +0x08
        float fDisplayTime;           // +0x10
        float fTimer;                 // +0x14
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };

protected:
    virtual void PerformInputProcessing(InputEvent const* apQueueHead);
    // src: PC_PDB_2019 (callee)
    void DeactivateMessageIndex(uint32_t auiIndex);

public:
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;  // +0x20
    uint32_t uiCurrentMessageIndex;                     // +0x38
    int32_t iCurrentMessageGroup;                       // +0x3c
    BSSpinLock HelpMessageArrayLock;                    // +0x40
    bool QueueRefreshDescriptions;                      // +0x48
};

// src: PC_PDB_2019 0x141277190
void HelpMessageManager::PerformInputProcessing(InputEvent const* apQueueHead)
{
    BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
    for (const InputEvent* pEvent = apQueueHead; pEvent && ActiveArray.size; pEvent = pEvent->pNext) {
        const BSFixedString& userEvent = pEvent->QUserEvent();
        uint32_t count = ActiveArray.size;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (ActiveArray[i].UserEvent == userEvent) {
                index = i;
            }
        }
        DeactivateMessageIndex(index);
        if (pEvent->eEventType == 5) {
            QueueRefreshDescriptions = true;
        }
    }
}
}   // namespace f4m_141277190

// @f4 0x141277260
namespace f4m_141277260 {
struct Object_141277260
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint32_t nextFree; 
    uint32_t refCount; 
    uint32_t unk30; 
    uint32_t generation; 
    uint32_t unk38; 
    uint32_t unk3c; 
};

struct Manager_141277260
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    Object_141277260* entries; 
    uint64_t unk28; 
    uint32_t count; 
    uint32_t unk34; 
    uint32_t freeIndex; 
    uint32_t generation; 
    BSSpinLock lock; 
};

bool FUN_141277560(Object_141277260* entry);

void FUN_141277260(Manager_141277260* manager, uint32_t index)
{
    BSAutoLock<BSSpinLock> guard(manager->lock);

    uint32_t count = manager->count;
    if (manager->freeIndex >= count && index < count)
    {
        Object_141277260* entry = &manager->entries[index];
        if (FUN_141277560(entry))
        {
            uint32_t generation = manager->generation;
            if (generation == 0 || generation == entry->generation)
            {
                --entry->refCount;
                entry->nextFree = 0;
                manager->freeIndex = index;
            }
        }
    }
}
}   // namespace f4m_141277260

// @f4 0x1412773a0
namespace f4m_1412773a0 {
// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (HelpMessageManager, Game/Interface/HelpMessageManager.cpp; bases not modelled)
class HelpMessageManager
{
public:
    // src: PC_PDB_2019 (HelpMessageManager::Data, 64 bytes; reduced to the members used here)
    struct Data
    {
        char unk00[0x2c];
        uint32_t uiShowCount;   // 2c
        char unk30[8];
        bool bVisible;          // 38
        char unk39[7];
    };

protected:
    void DeactivateMessageIndex(unsigned int auiIndex);

    void ClearCurrentMessage()
    {
        BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
        if (uiCurrentMessageIndex < ActiveArray.size) {
            if (ActiveArray[uiCurrentMessageIndex].uiShowCount == 0)
                ActiveArray[uiCurrentMessageIndex].bVisible = false;
            uiCurrentMessageIndex = (unsigned int)-1;
        }
    }

    void* unk00[4];
    BSTArray<Data> ActiveArray;          // 20
    unsigned int uiCurrentMessageIndex;  // 38
    int iCurrentMessageGroup;            // 3c
    BSSpinLock HelpMessageArrayLock;     // 40
    bool QueueRefreshDescriptions;       // 48
};

// src: PC_PDB_2019 0x1412773a0
// Hides a message; the current message is also cleared from the display.
void HelpMessageManager::DeactivateMessageIndex(unsigned int auiIndex)
{
    BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
    if (auiIndex < ActiveArray.size) {
        if (auiIndex == uiCurrentMessageIndex) {
            ActiveArray[auiIndex].uiShowCount = 0;
            ClearCurrentMessage();
        } else {
            ActiveArray[auiIndex].bVisible = false;
        }
    }
}
}   // namespace f4m_1412773a0

// @f4 0x141277560
namespace f4m_141277560 {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_rhs) const { return pData == a_rhs.pData; }

    const void* pData;              // 0x00
};

class BGSMessage;

// src: PC_PDB_2019 0x14204bb50
namespace InterfaceStrings
{
    const BSFixedString& QNoMenu();
}

// The interface: owns the open menus.
class UI
{
public:
    // src: PC_PDB_2019 0x142042160
    bool GetMenuOpen(const BSFixedString& a_menuName);

    void* unk000;                   // 0x000
    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* unk020;                   // 0x020
    void* unk028;                   // 0x028
    void* unk030;                   // 0x030
    void* unk038;                   // 0x038
    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
    void* unk070;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    void* unk088;                   // 0x088
    void* unk090;                   // 0x090
    void* unk098;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* unk0B0;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* unk0D0;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
    void* unk0E0;                   // 0x0E0
    void* unk0E8;                   // 0x0E8
    void* unk0F0;                   // 0x0F0
    void* unk0F8;                   // 0x0F8
    void* unk100;                   // 0x100
    void* unk108;                   // 0x108
    void* unk110;                   // 0x110
    void* unk118;                   // 0x118
    void* unk120;                   // 0x120
    void* unk128;                   // 0x128
    void* unk130;                   // 0x130
    void* unk138;                   // 0x138
    void* unk140;                   // 0x140
    void* unk148;                   // 0x148
    void* unk150;                   // 0x150
    void* unk158;                   // 0x158
    void* unk160;                   // 0x160
    void* unk168;                   // 0x168
    void* unk170;                   // 0x170
    void* unk178;                   // 0x178
    void* unk180;                   // 0x180
    void* unk188;                   // 0x188
    void* unk190;                   // 0x190
    void* unk198;                   // 0x198
    void* unk1A0;                   // 0x1A0
    void* unk1A8;                   // 0x1A8
    void* unk1B0;                   // 0x1B0
    void* unk1B8;                   // 0x1B8
    void* unk1C0;                   // 0x1C0
    void* unk1C8;                   // 0x1C8
    void* unk1D0;                   // 0x1D0
    void* unk1D8;                   // 0x1D8
    unsigned int unk1E0;            // 0x1E0
};

extern UI* DAT_1458d0898;               // the interface's instance pointer
extern unsigned int DAT_1458d4178;      // guard of the static
extern BSFixedString DAT_1458d4170;     // the static
extern void FUN_142b57d10();            // destructor of the static

class HelpMessageManager
{
public:
    // One help message and where it is shown.
    class Data
    {
    public:
        const BGSMessage* pMessageForm;     // 0x00
        BSFixedString strEvent;             // 0x08
        BSFixedString strMsg;               // 0x10
        BSFixedString strContext;           // 0x18

        // src: PC_PDB_2019 0x141277560
        bool IsInContext() const;

    private:
        // The name every menu accepts: an empty string. This accessor is inlined at its call.
        static const BSFixedString& QEmptyString()
        {
            // Q14: initialisation of the function-local static, written out.
            unsigned int flags = DAT_1458d4178;
            if ((flags & 1) == 0)
            {
                flags |= 1;
                DAT_1458d4178 = flags;
                new (&DAT_1458d4170) BSFixedString("");
                atexit(FUN_142b57d10);
            }
            return DAT_1458d4170;
        }
    };
};

// src: PC_PDB_2019 0x141277560
bool HelpMessageManager::Data::IsInContext() const
{
    return strContext == InterfaceStrings::QNoMenu()
               ? DAT_1458d0898->unk1E0 <= 0
               : (strContext == QEmptyString() || DAT_1458d0898->GetMenuOpen(strContext));
}
}   // namespace f4m_141277560

// @f4 0x141277960
namespace f4m_141277960 {
class BGSMessage;
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
};
class HelpMessageManager {
public:
    class Data {
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};
typedef HelpMessageManager::Data MessageData;
template<> template<>
// src: PC_PDB_2019 0x141277960
void BSTArray<MessageData, BSTArrayHeapAllocator>::ConstructItems<const MessageData&>(
    unsigned aiStartIndex, unsigned aiCount, const MessageData& aP0)
{
    MessageData* next = static_cast<MessageData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MessageData(aP0);
}
}   // namespace f4m_141277960
