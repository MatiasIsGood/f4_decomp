// src/f4staging/f4blk_140570000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14057a030
namespace f4m_14057a030 {
// BGSRefAlias destructor: frees the owned fill data, removes this alias from the global alias maps (deleting the
// mapped values), then runs the base alias destructor.  src: RTTI (vtables of BGSRefAlias and BGSBaseAlias)

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* heap, int* initState);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// A mapped value deleted through its virtual destructor.
struct AliasObject {
    virtual ~AliasObject();
};

// A mapped value that is a heap array.
struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct AliasEntry {
    void* key;
    void* value;
    AliasEntry* next;
};

struct AliasMap {
    AliasEntry* Find(void* key)
    {
        AliasEntry* result = 0;
        if (entries) {
            uint32_t hash = (uint32_t)((uint64_t)key >> 3);
            AliasEntry* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool GetAt(void* key, void*& value)
    {
        AliasEntry* e = Find(key);
        bool found = e != 0;
        if (found)
            value = e->value;
        return found;
    }

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    AliasEntry* sentinel;
    void* allocator;
    AliasEntry* entries;
};

extern AliasMap DAT_143714138;
extern AliasMap DAT_143714198;
extern AliasMap DAT_1437141c8;
extern AliasMap DAT_1437141f8;
extern AliasMap DAT_143714228;
extern AliasMap DAT_143714258;
extern AliasMap DAT_143714288;
extern AliasMap DAT_1437142b8;
extern AliasMap DAT_1437142e8;
extern AliasMap DAT_143714350;
extern AliasMap DAT_143714380;
extern uint8_t* DAT_1458cf080;

void FUN_14072aa20(void* fill);
void FUN_14056c350(void* alias);
void FUN_14057f200(AliasMap* map, AliasEntry* entries, uint32_t hash, void** key, uint32_t* removed);

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias() {}

    BSFixedString aliasName;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    ~BGSRefAlias();

    void* fillData;
};

BGSRefAlias::~BGSRefAlias()
{
    void* fill = fillData;
    if (fill) {
        FUN_14072aa20(fill);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(fill, false);
    }

    uint32_t hash;
    {
        FUN_141b10830(&hash, (uint64_t)this, 0);
        if (DAT_143714138.entries) {
            AliasEntry* e = &DAT_143714138.entries[size_t(hash) & (DAT_143714138.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_143714138.sentinel) {
                            if (prev)
                                prev->next = DAT_143714138.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_143714138.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_143714138.sentinel);
            }
        }
    }
    {
        void* found;
        if (DAT_143714198.GetAt(this, found)) {
            AliasObject* value = (AliasObject*)found;
            if (value)
                delete value;
        if (DAT_143714198.entries) {
            AliasEntry* e = &DAT_143714198.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_143714198.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_143714198.sentinel) {
                            if (prev)
                                prev->next = DAT_143714198.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_143714198.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_143714198.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (DAT_1437141c8.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                FUN_141b10fc0(static_cast<BSTArrayBase*>(value));
                FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(value));
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(value, false);
            }
        if (DAT_1437141c8.entries) {
            AliasEntry* e = &DAT_1437141c8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_1437141c8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_1437141c8.sentinel) {
                            if (prev)
                                prev->next = DAT_1437141c8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_1437141c8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_1437141c8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (DAT_1437142b8.GetAt(this, found)) {
            AliasObject* value = (AliasObject*)found;
            if (value)
                delete value;
        if (DAT_1437142b8.entries) {
            AliasEntry* e = &DAT_1437142b8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_1437142b8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_1437142b8.sentinel) {
                            if (prev)
                                prev->next = DAT_1437142b8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_1437142b8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_1437142b8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (DAT_1437142e8.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                FUN_141b10fc0(static_cast<BSTArrayBase*>(value));
                FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(value));
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(value, false);
            }
        if (DAT_1437142e8.entries) {
            AliasEntry* e = &DAT_1437142e8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_1437142e8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_1437142e8.sentinel) {
                            if (prev)
                                prev->next = DAT_1437142e8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_1437142e8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_1437142e8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (DAT_1437141f8.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                FUN_141b10fc0(static_cast<BSTArrayBase*>(value));
                FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(value));
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(value, false);
            }
        if (DAT_1437141f8.entries) {
            AliasEntry* e = &DAT_1437141f8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_1437141f8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_1437141f8.sentinel) {
                            if (prev)
                                prev->next = DAT_1437141f8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_1437141f8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_1437141f8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (DAT_143714228.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                FUN_141b10fc0(static_cast<BSTArrayBase*>(value));
                FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(value));
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(value, false);
            }
        if (DAT_143714228.entries) {
            AliasEntry* e = &DAT_143714228.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_143714228.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_143714228.sentinel) {
                            if (prev)
                                prev->next = DAT_143714228.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_143714228.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_143714228.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (DAT_143714258.GetAt(this, found)) {
            AliasObject* value = (AliasObject*)found;
            if (value)
                delete value;
        if (DAT_143714258.entries) {
            AliasEntry* e = &DAT_143714258.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_143714258.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_143714258.sentinel) {
                            if (prev)
                                prev->next = DAT_143714258.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_143714258.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_143714258.sentinel);
            }
        }
        }
    }
    {
        if (DAT_143714288.entries) {
            AliasEntry* e = &DAT_143714288.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_143714288.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_143714288.sentinel) {
                            if (prev)
                                prev->next = DAT_143714288.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_143714288.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_143714288.sentinel);
            }
        }
    }

    if (!DAT_1458cf080[0x100d])
        FUN_14056c350(this);

    {
        if (DAT_143714350.entries) {
            AliasEntry* e = &DAT_143714350.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (DAT_143714350.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == DAT_143714350.sentinel) {
                            if (prev)
                                prev->next = DAT_143714350.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++DAT_143714350.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != DAT_143714350.sentinel);
            }
        }
    }

    void* key = this;
    FUN_14057f200(&DAT_143714380, DAT_143714380.entries, (uint32_t)((uint64_t)this >> 3), &key, &hash);
}
}   // namespace f4m_14057a030
