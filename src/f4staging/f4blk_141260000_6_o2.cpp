// src/f4staging/f4blk_141260000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141266820
namespace f4m_141266820 {
struct Form_141266820
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x24 - 0x1b];
    uint16_t flags;          // 0x24
    bool IsBit5() const { return (flags >> 5) & 1; }

};

struct Ref_141266820
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x200 - 0x1b];
    void* f200;
    char pad208[0x2cf - 0x208];
    uint8_t f2cf;
};

struct Handle_141266820
{
    Ref_141266820* object;
};

struct Result_141266820
{
    char pad00[0xe8];
    void* fe8;
};

Form_141266820* FUN_1401a7c70(Handle_141266820* handle, uint32_t arg);
Result_141266820* FUN_14034c870(Ref_141266820* ref, void* arg, uint32_t flag);

struct Owner_141266820
{
    char pad00[0x410];
    int state;      // 0x410

    bool FUN_141266820(Handle_141266820* handle, uint32_t arg);
};

bool Owner_141266820::FUN_141266820(Handle_141266820* handle, uint32_t arg)
{
    bool result = false;
    Form_141266820* form = FUN_1401a7c70(handle, arg);
    if (state == 2 && form && form->IsBit5())
    {
        Ref_141266820* obj = handle->object;
        Ref_141266820* ref = obj->type == 0x2b ? obj : 0;
        if (ref && (uint8_t)(ref->f2cf - 10) <= 1)
        {
            Result_141266820* r = FUN_14034c870(ref, ref->f200, 0);
            if (r && r->fe8)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_141266820

// @f4 0x141266d50
namespace f4m_141266d50 {
void FUN_140011500(void* target);

int32_t FUN_141266d50(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_141266d50

// @f4 0x141266d80
namespace f4m_141266d80 {
void FUN_1400115b0(void* target);

int32_t FUN_141266d80(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_141266d80

// @f4 0x141266da0
namespace f4m_141266da0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_141266da0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141266da0

// @f4 0x141266dd0
namespace f4m_141266dd0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_141266dd0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141266dd0

// @f4 0x141266e20
namespace f4m_141266e20 {
struct Arg1;
struct Localm18;
struct Object;
struct Type3_0;
struct Type4_8;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Localm18
{
	char pad00[0x10];
};

struct Object
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Type4_8
{
	char pad00[0x43d];
	unsigned char u43d;
};

unsigned char FUN_14008d110(Arg1*);
void FUN_1401a5db0(void*, unsigned __int64, unsigned __int64, unsigned int);
void FUN_1403fb9f0(unsigned __int64, void*);
void FUN_1401a5f50(void*);

unsigned int FUN_141266e20(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	unsigned char r0 = FUN_14008d110(apArg1);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	FUN_1401a5db0(&kLocalm18, apArg1->ue0, apArg1->u100, 1);
	FUN_1403fb9f0(apThis->p0->u0, &kLocalm18);
	apThis->p8->u43d = 1;
	FUN_1401a5f50(&kLocalm18);
	}
	}
	}
	return 1;
}
}   // namespace f4m_141266e20

// @f4 0x141266ec0
namespace f4m_141266ec0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

// An array of 16-bit stack ids that keeps up to four ids inside the object.
struct StackIDArray
{
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        uint16_t aLocal[4];
        uint16_t* pData;
    };
    uint32_t uiSize;

    class const_iterator
    {
    public:
        const_iterator(const uint16_t* apEntry) : pEntry(apEntry) {}
        const uint16_t& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const uint16_t* pEntry;
    };

    const uint16_t* GetData() const { return bLocal ? aLocal : pData; }
    const_iterator begin() const { return uiSize == 0 ? 0 : GetData(); }
    const_iterator end() const { return uiSize == 0 ? 0 : GetData() + uiSize; }
};

class InventoryUserUIInterfaceEntry
{
public:
    void AddStackID(uint32_t auiStackID);

    uint32_t uiObjectID;
    uint32_t uiPad04;
    StackIDArray StackIDs;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return reinterpret_cast<T*>(this->pBuffer)[auiIndex]; }
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator> EntryArray;

// Merges the stack ids of one entry into the matching entry of the array, or appends the entry.
struct MergeEntryFunctor
{
    EntryArray* pEntries;

    BSContainer::ForEachResult FUN_141266ec0(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// src: reasoned name 0x141266ec0
BSContainer::ForEachResult MergeEntryFunctor::FUN_141266ec0(const InventoryUserUIInterfaceEntry& arEntry) const
{
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < pEntries->size; ++i)
    {
        InventoryUserUIInterfaceEntry& kExisting = (*pEntries)[i];
        if (arEntry.uiObjectID == kExisting.uiObjectID)
        {
            for (uint16_t usStackID : arEntry.StackIDs)
                kExisting.AddStackID(usStackID);
            bFound = true;
        }
    }
    if (!bFound)
        pEntries->Add(arEntry);
    return BSContainer::kContinue;
}
}   // namespace f4m_141266ec0
