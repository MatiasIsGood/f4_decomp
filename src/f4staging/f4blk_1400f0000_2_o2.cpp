// src/f4staging/f4blk_1400f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1400f2010
namespace f4m_1400f2010 {
// addr: 0x1400f2010
// src: PC_PDB_2019 0x1400f2010
// src: public symbol name, PC_PDB_2019 0x1400f2010

// BSFixedString
struct BSFixedString_1400f2010
{
    const char* pData;

    ~BSFixedString_1400f2010() { FUN_141b41e60(); }

    // release
    void FUN_141b41e60() throw();
};

// BSResource::EntryBase
struct EntryBase_1400f2010;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_1400f2010* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1400f2010
{
    EntryBase_1400f2010* pHead;
    EntryBase_1400f2010* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_1400f0620(EntryBase_1400f2010* apEntry) throw();
};

// BSResource::EntryDB for face geometry tri data
struct EntryDB_1400f2010
{
    uint8_t pad00000[0x11700];
    EntryQueue_1400f2010 queues[32];
    uint32_t uiQueueIndex;
};

extern EntryDB_1400f2010* DAT_1458d08a0;

// BSResource::RHandleType
struct RHandle_1400f2010
{
    EntryBase_1400f2010* pEntry;

    RHandle_1400f2010(EntryBase_1400f2010* apEntry) : pEntry(apEntry) {}

    ~RHandle_1400f2010()
    {
        EntryBase_1400f2010* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400f2010* pDB = DAT_1458d08a0;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 31;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
                ((EntryQueue_1400f2010*)&((void**)pDB->queues)[(uiSlot << 1) + uiSlot])->FUN_1400f0620(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_1400f2010
{
    BSFixedString_1400f2010 name;
    uint64_t uiData;
    BSFixedString_1400f2010 path;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_1400f2010
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiPad10;
    StreamRequest_1400f2010* pNext;
    uint8_t pad20[0x18];
    EntryBase_1400f2010* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_1400f2010
{
    StreamRequest_1400f2010* cells[0x400];
    uint8_t areas[0x200];

    // Add
    void FUN_1400ed160(StreamRequest_1400f2010* apObject) throw();
};

// resource streamer with 512 request slots
struct Streamer_1400f2010
{
    StreamRequest_1400f2010* pTable[0x400];
    StreamRequest_1400f2010 objects[0x200];
    PtrMultiProdCons_1400f2010 freeList;
    PtrMultiProdCons_1400f2010 queue;
    CArgs_1400f2010 cargs[0x200];

    // ReleaseRequest
    void ReleaseRequest(StreamRequest_1400f2010* apReq)
    {
        RHandle_1400f2010 kHandle(apReq->pEntry);
        apReq->pEntry = 0;

        cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_1400f2010();

        queue.FUN_1400ed160(apReq);
    }

    // ReleaseRequestList
    void FUN_1400f2010(StreamRequest_1400f2010*& apHead);
};

void Streamer_1400f2010::FUN_1400f2010(StreamRequest_1400f2010*& apHead)
{
    StreamRequest_1400f2010* pReq = apHead;
    while (pReq)
    {
        StreamRequest_1400f2010* pNext = pReq->pNext;
        ReleaseRequest(pReq);
        pReq = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1400f2010

// @f4 0x1400f22b0
namespace f4m_1400f22b0 {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool FUN_1400e7360(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool FUN_1400f22b0(Holder* holder, uint32_t* id)
{
    Object* obj = &holder->inner;
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return FUN_1400e7360(obj, data, value, id, &result);
}
}   // namespace f4m_1400f22b0

// @f4 0x1400f2300
namespace f4m_1400f2300 {
struct TaggedRBNode_1400f2300 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1400f2300* left;
    TaggedRBNode_1400f2300* right;
    TaggedRBNode_1400f2300** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1400f2300* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1400f2300*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1400f2300* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_1400e7b80(TaggedRBNode_1400f2300** rootPtr, TaggedRBNode_1400f2300*& x, TaggedRBNode_1400f2300*& xParent);
extern bool FUN_1400e7f40(TaggedRBNode_1400f2300** rootPtr, TaggedRBNode_1400f2300*& x, TaggedRBNode_1400f2300*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1400f2300(TaggedRBNode_1400f2300* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1400f2300** rootPtr = node->rootPtr;
    TaggedRBNode_1400f2300* x;
    TaggedRBNode_1400f2300* xParent;
    TaggedRBNode_1400f2300* y = node;
    TaggedRBNode_1400f2300* cx;
    TaggedRBNode_1400f2300* cp;

    TaggedRBNode_1400f2300* left = node->left;
    TaggedRBNode_1400f2300* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1400f2300* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_1400e7b80(rootPtr, x, xParent);
            } else {
                done = FUN_1400e7f40(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1400f2300

// @f4 0x1400f24a0
namespace f4m_1400f24a0 {
struct TaggedRBNode_1400f24a0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1400f24a0* left;
    TaggedRBNode_1400f24a0* right;
    TaggedRBNode_1400f24a0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1400f24a0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1400f24a0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1400f24a0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_1400e7cc0(TaggedRBNode_1400f24a0** rootPtr, TaggedRBNode_1400f24a0*& x, TaggedRBNode_1400f24a0*& xParent);
extern bool FUN_1400e8080(TaggedRBNode_1400f24a0** rootPtr, TaggedRBNode_1400f24a0*& x, TaggedRBNode_1400f24a0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1400f24a0(TaggedRBNode_1400f24a0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1400f24a0** rootPtr = node->rootPtr;
    TaggedRBNode_1400f24a0* x;
    TaggedRBNode_1400f24a0* xParent;
    TaggedRBNode_1400f24a0* y = node;
    TaggedRBNode_1400f24a0* cx;
    TaggedRBNode_1400f24a0* cp;

    TaggedRBNode_1400f24a0* left = node->left;
    TaggedRBNode_1400f24a0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1400f24a0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_1400e7cc0(rootPtr, x, xParent);
            } else {
                done = FUN_1400e8080(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1400f24a0

// @f4 0x1400f2640
namespace f4m_1400f2640 {
struct TaggedRBNode_1400f2640 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1400f2640* left;
    TaggedRBNode_1400f2640* right;
    TaggedRBNode_1400f2640** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1400f2640* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1400f2640*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1400f2640* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_1400e7e00(TaggedRBNode_1400f2640** rootPtr, TaggedRBNode_1400f2640*& x, TaggedRBNode_1400f2640*& xParent);
extern bool FUN_1400e81c0(TaggedRBNode_1400f2640** rootPtr, TaggedRBNode_1400f2640*& x, TaggedRBNode_1400f2640*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1400f2640(TaggedRBNode_1400f2640* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1400f2640** rootPtr = node->rootPtr;
    TaggedRBNode_1400f2640* x;
    TaggedRBNode_1400f2640* xParent;
    TaggedRBNode_1400f2640* y = node;
    TaggedRBNode_1400f2640* cx;
    TaggedRBNode_1400f2640* cp;

    TaggedRBNode_1400f2640* left = node->left;
    TaggedRBNode_1400f2640* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1400f2640* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_1400e7e00(rootPtr, x, xParent);
            } else {
                done = FUN_1400e81c0(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1400f2640

// @f4 0x1400f27e0
namespace f4m_1400f27e0 {
// The worker; its fifth argument receives a value the caller does not need.
void* FUN_1400e7360(void* a, void* b, void* c, void* d, void** unused);

// Forward to FUN_1400e7360, discarding its extra output.
void* FUN_1400f27e0(void* a, void* b, void* c, void* d)
{
    void* unused;
    return FUN_1400e7360(a, b, c, d, &unused);
}
}   // namespace f4m_1400f27e0

// @f4 0x1400f2800
namespace f4m_1400f2800 {
void FUN_1400f28b0(void*, void*);

void* FUN_1400f2800(void* apArg1, void* apArg2)
{
    FUN_1400f28b0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1400f2800

// @f4 0x1400f2820
namespace f4m_1400f2820 {
// FUN_1400f2820: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_1400f2820
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1400e7200(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_1400f2820
{
	void*           vtbl;   // 00
	Table_1400f2820 table;  // 08

	void FUN_1400f2820(const uint32_t& a_key, void* a_value);
};
void Owner_1400f2820::FUN_1400f2820(const uint32_t& a_key, void* a_value)
{
	Table_1400f2820* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1400e7200(t->entries, hash, a_key, value);
}
}   // namespace f4m_1400f2820

// @f4 0x1400f2880
namespace f4m_1400f2880 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1400e7200(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1400f2880(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1400e7200(a, b, c, d, &value);
}
}   // namespace f4m_1400f2880

// @f4 0x1400f28b0
namespace f4m_1400f28b0 {
extern "C" {
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, int seed);
    void FUN_1400eaee0(void* dst, const void* src);
}

struct ValObj_1400f28b0 {
    void (**vtbl)(...);
    uint8_t pad08[0x28];
    volatile long uiRefCount;
    void Destroy(uint32_t flag) {
        reinterpret_cast<void (*)(ValObj_1400f28b0*, uint32_t)>(vtbl[0])(this, flag);
    }
};
struct Entry_1400f28b0 {
    uint32_t key;
    uint32_t pad04;
    ValObj_1400f28b0* val;
    Entry_1400f28b0* next;
};

struct Iter_1400f28b0 {
    Entry_1400f28b0* cur;
    Entry_1400f28b0* end;
};

struct Table_1400f28b0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_1400f28b0* sentinel;
    uint64_t pad18;
    Entry_1400f28b0* entries;

    Iter_1400f28b0 RemoveAtImpl(Iter_1400f28b0 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x1400f28b0
Iter_1400f28b0 Table_1400f28b0::RemoveAtImpl(Iter_1400f28b0 pos)
{
    Entry_1400f28b0* cur = pos.cur;
    if (cur) {
        Entry_1400f28b0* next = cur->next;
        if (next) {
            Entry_1400f28b0* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                Entry_1400f28b0* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_1400eaee0(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj_1400f28b0* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy(1);
            }
            ++freeCount;
        }
        bool go = true;
        Entry_1400f28b0* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_1400f28b0 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_1400f28b0

// @f4 0x1400f29b0
namespace f4m_1400f29b0 {
struct FUN_1400f29b0_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_1400f29b0_Hash {
    uint32_t value;
};

void FUN_141b107a0(FUN_1400f29b0_Hash* result, uint32_t key, int seed);
void* FUN_1400e7200(FUN_1400f29b0_Table* table, void* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);

// Hashes the key and inserts the key and value pair into the table's entry storage.
void* FUN_1400f29b0(FUN_1400f29b0_Table* table, const uint32_t* key, uint64_t value)
{
    FUN_1400f29b0_Hash hash;
    FUN_141b107a0(&hash, *key, 0);
    uint64_t pending = value;
    return FUN_1400e7200(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_1400f29b0

// @f4 0x1400f2a10
namespace f4m_1400f2a10 {
struct Block_1400f2a10 {
    uint64_t raw[0xc00 / 8];
    Block_1400f2a10* next;
};

struct BlockQueue_1400f2a10 {
    uint64_t unk00;
    Block_1400f2a10* head;
    Block_1400f2a10** tailPtr;
    Block_1400f2a10* tail;
    Block_1400f2a10* freeList;
    uint64_t unk28;
    Block_1400f2a10* cur;

    void FUN_141b138c0(Block_1400f2a10* blk);
    void FUN_1400f2a10(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_1400f2a10::FUN_1400f2a10(bool freeBlock) {
    Block_1400f2a10* blk = head;
    Block_1400f2a10* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        FUN_141b138c0(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_1400f2a10

// @f4 0x1400f2a90
namespace f4m_1400f2a90 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_1400f2a90 {
    uint8_t items[0x30];
    Page_1400f2a90* next;
};

struct ChunkQueue_1400f2a90 {
    uint64_t unk00;
    Page_1400f2a90* head;
    Page_1400f2a90** tailNext;
    Page_1400f2a90* tail;
    Page_1400f2a90* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1400f2a90(ChunkQueue_1400f2a90* queue, bool freePages) {
    Page_1400f2a90* cur = queue->head;
    Page_1400f2a90* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1400f2a90

// @f4 0x1400f2b00
namespace f4m_1400f2b00 {
struct Entry;

struct FormTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1400e7360(FormTable* table, Entry* entries, uint32_t hash, const uint32_t& key, bool* movedEntry);

bool FUN_1400f2b00(FormTable* table, const uint32_t& key)
{
    bool movedEntry;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return FUN_1400e7360(table, table->entries, hash, key, &movedEntry);
}
}   // namespace f4m_1400f2b00

// @f4 0x1400f2bb0
namespace f4m_1400f2bb0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f2bb0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_1400f2bb0(const Entry_1400f2bb0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_1400f2bb0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f2bb0* pNextDead;
    uint8_t pad20[0x18];
    Entry_1400f2bb0* pEntry;
};

struct LightLock_1400f2bb0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400f2bb0 {
    LightLock_1400f2bb0* pLock;
    explicit AutoLightLock_1400f2bb0(LightLock_1400f2bb0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f2bb0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_1400f2bb0* __fastcall FUN_1400f3960(void* streamer, const BSResource::Entry_1400f2bb0* entry);
BSResource::StreamRequest_1400f2bb0* __fastcall FUN_1400e7680(BSResource::StreamRequest_1400f2bb0* node);
void __fastcall FUN_1400f2300(BSResource::StreamRequest_1400f2bb0* node);
void __fastcall FUN_1400f30d0(void* streamer, BSResource::StreamRequest_1400f2bb0* req);
BSResource::StreamRequest_1400f2bb0* __fastcall FUN_1400efcc0(void* queue);
void __fastcall FUN_1400f3ae0(void* streamer, BSResource::StreamRequest_1400f2bb0* req);
void __fastcall FUN_1400f1f00(void* streamer, BSResource::StreamRequest_1400f2bb0*& deadHead);
}

namespace BSResource {

struct Streamer_1400f2bb0 {
    uint8_t pad0[0x50000];
    uint8_t kQueue[0x40400];
    LightLock_1400f2bb0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f2bb0* pCurrent;

    void RescheduleEntry(Entry_1400f2bb0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x1400f2bb0
void Streamer_1400f2bb0::RescheduleEntry(Entry_1400f2bb0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_1400f2bb0* pDeadHead = 0;
    {
        AutoLightLock_1400f2bb0 guard(kLock);
        StreamRequest_1400f2bb0* pReq = FUN_1400f3960(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = FUN_1400e7680(pReq);
                }
                FUN_1400f2300(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                FUN_1400f30d0(this, pReq);
            }
        } else {
            for (StreamRequest_1400f2bb0* pQReq = FUN_1400efcc0(kQueue); pQReq != 0; pQReq = FUN_1400efcc0(kQueue)) {
                _mm_mfence();
                if (IsPending_1400f2bb0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    FUN_1400f30d0(this, pQReq);
                    FUN_1400f3ae0(this, pQReq);
                    continue;
                }
                StreamRequest_1400f2bb0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    FUN_1400f1f00(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_1400f2bb0

// @f4 0x1400f2d90
namespace f4m_1400f2d90 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f2d90 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_1400f2d90(const Entry_1400f2d90* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_1400f2d90 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f2d90* pNextDead;
    uint8_t pad20[0x18];
    Entry_1400f2d90* pEntry;
};

struct LightLock_1400f2d90 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400f2d90 {
    LightLock_1400f2d90* pLock;
    explicit AutoLightLock_1400f2d90(LightLock_1400f2d90& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f2d90() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_1400f2d90* __fastcall FUN_1400f39e0(void* streamer, const BSResource::Entry_1400f2d90* entry);
BSResource::StreamRequest_1400f2d90* __fastcall FUN_1400e76f0(BSResource::StreamRequest_1400f2d90* node);
void __fastcall FUN_1400f24a0(BSResource::StreamRequest_1400f2d90* node);
void __fastcall FUN_1400f3160(void* streamer, BSResource::StreamRequest_1400f2d90* req);
BSResource::StreamRequest_1400f2d90* __fastcall FUN_1400efd80(void* queue);
void __fastcall FUN_1400f3b50(void* streamer, BSResource::StreamRequest_1400f2d90* req);
void __fastcall FUN_1400f2010(void* streamer, BSResource::StreamRequest_1400f2d90*& deadHead);
}

namespace BSResource {

struct Streamer_1400f2d90 {
    uint8_t pad0[0xa000];
    uint8_t kQueue[0x7400];
    LightLock_1400f2d90 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f2d90* pCurrent;

    void RescheduleEntry(Entry_1400f2d90* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x1400f2d90
void Streamer_1400f2d90::RescheduleEntry(Entry_1400f2d90* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_1400f2d90* pDeadHead = 0;
    {
        AutoLightLock_1400f2d90 guard(kLock);
        StreamRequest_1400f2d90* pReq = FUN_1400f39e0(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = FUN_1400e76f0(pReq);
                }
                FUN_1400f24a0(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                FUN_1400f3160(this, pReq);
            }
        } else {
            for (StreamRequest_1400f2d90* pQReq = FUN_1400efd80(kQueue); pQReq != 0; pQReq = FUN_1400efd80(kQueue)) {
                _mm_mfence();
                if (IsPending_1400f2d90(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    FUN_1400f3160(this, pQReq);
                    FUN_1400f3b50(this, pQReq);
                    continue;
                }
                StreamRequest_1400f2d90* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    FUN_1400f2010(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_1400f2d90

// @f4 0x1400f2f70
namespace f4m_1400f2f70 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0xc00];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_1400f2f70(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xc00) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0xc08);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x18;
    return slot;
}
}   // namespace f4m_1400f2f70
