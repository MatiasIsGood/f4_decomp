// src/f4staging/f4blk_140b00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140b0b010
namespace f4m_140b0b010 {
class InventoryUserUIInterfaceEntry {
public:
    unsigned int itemID;

    const unsigned short* GetStackIDs() const {
        return stackIDs.capacity & kInlineStackIDs ? stackIDs.local : stackIDs.heap;
    }

private:
    enum { kInlineStackIDs = 0x80000000u };

    struct StackIndexArray {
        unsigned int capacity;
        union {
            unsigned short local[4];
            unsigned short* heap;
        };
        unsigned int count;
    } stackIDs;
};

class ContainerMenuBase {
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry& lhs, const InventoryUserUIInterfaceEntry& rhs) const;

    private:
        enum SORT_ON_FIELD {
            kSortByName,
        };

        static int Sort(unsigned int lhsItemID, unsigned int rhsItemID, unsigned int lhsStackID,
                        unsigned int rhsStackID, SORT_ON_FIELD sortField);

        SORT_ON_FIELD sortFields[14];
        unsigned int activeList;
    };
};

// src: PC_PDB_2019 0x140b0b010
int ContainerMenuBase::ItemSorter::operator()(const InventoryUserUIInterfaceEntry& lhs,
                                              const InventoryUserUIInterfaceEntry& rhs) const {
    const unsigned int rhsStackID = rhs.GetStackIDs()[0];
    const unsigned int lhsStackID = lhs.GetStackIDs()[0];
    const SORT_ON_FIELD field = sortFields[activeList];
    const unsigned int rhsItemID = rhs.itemID;
    return Sort(lhs.itemID, rhsItemID, lhsStackID, rhsStackID, field);
}
}   // namespace f4m_140b0b010

// @f4 0x140b0b7a0
namespace f4m_140b0b7a0 {
void FUN_140aed200(char*, uint32_t*);
void FUN_140b09790(void*, uint32_t*);
void FUN_140b10680(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b0b7a0(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x428)) = value1;
    {
        uint32_t out1 = value1;
        FUN_140b09790((arg0 + 0x418), &out1);
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x428));
    {
        uint32_t out1 = value3;
        FUN_140aed200((arg0 + 0x220), &out1);
    }
    FUN_140b10680((arg0 + 0x220), (arg0 + 0xE0));
}
}   // namespace f4m_140b0b7a0

// @f4 0x140b0b810
namespace f4m_140b0b810 {
void FUN_1420f1d40(char*, bool);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b0b810(char* arg0, uint32_t arg1)
{
    uint32_t value1 = arg1 - 1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x410)) = arg1;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x178));
    bool value3 = value1 <= 1;
    FUN_1420f1d40(value2, value3);
}
}   // namespace f4m_140b0b810

// @f4 0x140b0ba00
namespace f4m_140b0ba00 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Entry_140b0ba00
{
    void* first;
    void* second;
};

struct Holder_140b0ba00
{
    char pad00[0x58];
    Entry_140b0ba00* entries;           // 0x58
    uint32_t capacity;                  // 0x60
    char pad64[4];
    uint32_t count;                     // 0x68
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;     // 0x78

    Entry_140b0ba00* begin() const { return count == 0 ? 0 : entries; }
    Entry_140b0ba00* end() const { return count == 0 ? 0 : entries + count; }
};

struct Player_140b0ba00
{
    char pad00[0xf8];
    Holder_140b0ba00* holder;           // 0xf8
};

struct Closure_140b0ba00
{
    Entry_140b0ba00* target;
    bool* found;
};

struct Visitor_140b0ba00
{
    void* context;
    Closure_140b0ba00* closure;
};

struct Manager_140b0ba00;

extern Player_140b0ba00* DAT_145aa4388;

Manager_140b0ba00* FUN_1404011f0(Player_140b0ba00* ref) throw();
void* FUN_1401a5f80() throw();
void FUN_140b0eff0(Manager_140b0ba00* manager, Visitor_140b0ba00* visitor) throw();

bool FUN_140b0ba00(Entry_140b0ba00* target)
{
    bool found = false;
    Closure_140b0ba00 closure = { target, &found };
    Player_140b0ba00* player = DAT_145aa4388;
    Holder_140b0ba00* holder = player->holder;
    if (holder)
    {
        BSAutoReadLock guard(&holder->lock);
        Entry_140b0ba00* it = holder->begin();
        Entry_140b0ba00* last = holder->end();
        for (; it != last; ++it)
        {
            if (it == closure.target)
                *closure.found = true;
            if (*closure.found)
                break;
        }
    }
    else
    {
        Manager_140b0ba00* manager = FUN_1404011f0(player);
        if (manager)
        {
            Visitor_140b0ba00 visitor = { FUN_1401a5f80(), &closure };
            FUN_140b0eff0(manager, &visitor);
        }
    }
    return found;
}
}   // namespace f4m_140b0ba00

// @f4 0x140b0bae0
namespace f4m_140b0bae0 {
extern "C" void* FUN_14204b130();

extern "C" uint32_t FUN_140b0bae0(void* self, void* arg)
{
    void* result = FUN_14204b130();
    uint64_t value = *reinterpret_cast<uint64_t*>(result);
    if (*reinterpret_cast<uint64_t*>(arg) == value && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(arg) + 8) == 0) {
        uint8_t* obj = reinterpret_cast<uint8_t*>(self) - 0xE8;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(vtable[0xE8 / 8]);
        func(obj, nullptr);
    }
    return 0;
}
}   // namespace f4m_140b0bae0

// @f4 0x140b0bb30
namespace f4m_140b0bb30 {
class ContainerMenuBase;

// src: RTTI (slot 20 of ContainerMenuBase's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b0bb30(ContainerMenuBase* object)
{
}
}   // namespace f4m_140b0bb30

// @f4 0x140b0bb40
namespace f4m_140b0bb40 {
class ContainerMenuBase;

bool FUN_140b0bb40(const ContainerMenuBase*)
{
    return false;
}
}   // namespace f4m_140b0bb40

// @f4 0x140b0bb50
namespace f4m_140b0bb50 {
class BarterMenu;

bool FUN_140b0bb50(const BarterMenu*)
{
    return false;
}
}   // namespace f4m_140b0bb50

// @f4 0x140b0bb60
namespace f4m_140b0bb60 {
class BarterMenu;

bool FUN_140b0bb60(const BarterMenu*)
{
    return false;
}
}   // namespace f4m_140b0bb60

// @f4 0x140b0bb70
namespace f4m_140b0bb70 {
class BarterMenu;

// src: RTTI (slot 25 of BarterMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b0bb70(BarterMenu* object)
{
}
}   // namespace f4m_140b0bb70

// @f4 0x140b0bb80
namespace f4m_140b0bb80 {
// A small array that keeps up to N elements in place; the top bit of the first word marks local storage.
template <class T, int N> class BSTSmallArray
{
public:
	uint32_t uiCapacity;
	union
	{
		T* pHeap;
		T Local[N];
	};
	uint32_t uiSize;

	const T* GetData() const { return (uiCapacity & 0x80000000) ? Local : pHeap; }
	const T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }
};

struct InventoryUserUIInterfaceEntry
{
	uint32_t uiHandleID;
	BSTSmallArray<uint16_t, 1> StackIndex;
};

extern const InventoryUserUIInterfaceEntry DAT_145a66bb0;

class InventoryUserUIInterface
{
public:
	const InventoryUserUIInterfaceEntry* EntryData() const
	{
		return *(const InventoryUserUIInterfaceEntry* const*)((const char*)this + 0x60);
	}
	uint32_t EntryCount() const { return *(const uint32_t*)((const char*)this + 0x70); }
	bool Suppressed() const { return *(const bool*)((const char*)this + 0x78); }

	const InventoryUserUIInterfaceEntry& GetEntry(int aiIndex) const
	{
		if (!Suppressed() && aiIndex >= 0 && (uint32_t)aiIndex < EntryCount())
			return EntryData()[(uint32_t)aiIndex];
		return DAT_145a66bb0;
	}
};

class BGSInventoryItem
{
public:
	int GetInventoryValue(uint32_t auiStackID, bool abUseBaseValue) const;
};

class BGSInventoryInterface
{
public:
	const BGSInventoryItem* RequestInventoryItem(const uint32_t& auiHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

class ContainerMenuBase
{
public:
	virtual ~ContainerMenuBase();

	const InventoryUserUIInterface& PlayerInv() const { return *(const InventoryUserUIInterface*)((const char*)this + 0x1a0); }
	const InventoryUserUIInterface& ContainerInv() const { return *(const InventoryUserUIInterface*)((const char*)this + 0x220); }

protected:
	virtual unsigned int GetItemValue(int aItemIndex, bool aInContainer);
};

// src: PC_PDB_2019 0x140b0bb80
unsigned int ContainerMenuBase::GetItemValue(int aItemIndex, bool aInContainer)
{
	const InventoryUserUIInterfaceEntry& entry = aInContainer ? ContainerInv().GetEntry(aItemIndex) : PlayerInv().GetEntry(aItemIndex);
	const BGSInventoryItem* pitem = DAT_1458d4980->RequestInventoryItem(entry.uiHandleID);
	if (pitem)
		return pitem->GetInventoryValue(entry.StackIndex[0], false);
	return 0;
}
}   // namespace f4m_140b0bb80

// @f4 0x140b0bc40
namespace f4m_140b0bc40 {
extern "C" uint8_t DAT_145a66bb0[];

void* FUN_140b0bc40(uint8_t* self, uint8_t flag, int32_t idx)
{
    if (flag) {
        if (!self[0x298] && idx >= 0 && static_cast<uint32_t>(idx) < *reinterpret_cast<uint32_t*>(self + 0x290)) {
            return *reinterpret_cast<uint8_t**>(self + 0x280) + static_cast<uint32_t>(idx) * 0x20ULL;
        }
    } else {
        if (!self[0x218] && idx >= 0 && static_cast<uint32_t>(idx) < *reinterpret_cast<uint32_t*>(self + 0x210)) {
            return *reinterpret_cast<uint8_t**>(self + 0x200) + static_cast<uint32_t>(idx) * 0x20ULL;
        }
    }
    return DAT_145a66bb0;
}
}   // namespace f4m_140b0bc40
