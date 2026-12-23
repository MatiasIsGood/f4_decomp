// src/f4staging/f4blk_140dd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ddf010
namespace f4m_140ddf010 {
class MovementMessageFreezeDirection;

extern uint32_t FUN_1424f5fc0();    // MovementMessageFreezeDirection::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf010
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageFreezeDirection>()
{
    uint32_t key = FUN_1424f5fc0();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddf010

// @f4 0x140ddf130
namespace f4m_140ddf130 {
class MovementMessageJump {
public:
    static uint32_t GetClassType();
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf130
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageJump>()
{
    uint32_t key = MovementMessageJump::GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddf130

// @f4 0x140ddf250
namespace f4m_140ddf250 {
extern "C" {
extern uint32_t FUN_145ac67f8;
extern const char FUN_142d401b8[];
void __fastcall FUN_141b10470(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler_140ddf250 {
    uint8_t pad00[0x18];
    Handler_140ddf250* pNext;
};

struct Entry_140ddf250 {
    uint32_t key;
    uint32_t pad04;
    Handler_140ddf250* val;
    Entry_140ddf250* next;
};

struct Table_140ddf250 {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler_140ddf250* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry_140ddf250* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry_140ddf250* pEntries;

    __forceinline bool EraseBucket(Entry_140ddf250* cur, uint32_t key, Handler_140ddf250** outVal) {
        Entry_140ddf250* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry_140ddf250* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry_140ddf250), next, sizeof(Entry_140ddf250));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf250
bool Table_140ddf250::UnregisterMessageHandler() {
    if (FUN_145ac67f8 == 0) {
        FUN_141b10470(&FUN_145ac67f8, FUN_142d401b8, 0, 0);
    }
    uint32_t key = FUN_145ac67f8;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    if (pEntries) {
        Entry_140ddf250* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler_140ddf250* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_140ddf250

// @f4 0x140ddf390
namespace f4m_140ddf390 {
extern "C" {
extern uint32_t FUN_145ac6800;
extern const char FUN_142d401f0[];
void __fastcall FUN_141b10470(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler_140ddf390 {
    uint8_t pad00[0x18];
    Handler_140ddf390* pNext;
};

struct Entry_140ddf390 {
    uint32_t key;
    uint32_t pad04;
    Handler_140ddf390* val;
    Entry_140ddf390* next;
};

struct Table_140ddf390 {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler_140ddf390* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry_140ddf390* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry_140ddf390* pEntries;

    __forceinline bool EraseBucket(Entry_140ddf390* cur, uint32_t key, Handler_140ddf390** outVal) {
        Entry_140ddf390* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry_140ddf390* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry_140ddf390), next, sizeof(Entry_140ddf390));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf390
bool Table_140ddf390::UnregisterMessageHandler() {
    if (FUN_145ac6800 == 0) {
        FUN_141b10470(&FUN_145ac6800, FUN_142d401f0, 0, 0);
    }
    uint32_t key = FUN_145ac6800;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    if (pEntries) {
        Entry_140ddf390* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler_140ddf390* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_140ddf390

// @f4 0x140ddf4d0
namespace f4m_140ddf4d0 {
extern "C" {
extern uint32_t FUN_145ac6804;
extern const char FUN_142d40210[];
void __fastcall FUN_141b10470(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler_140ddf4d0 {
    uint8_t pad00[0x18];
    Handler_140ddf4d0* pNext;
};

struct Entry_140ddf4d0 {
    uint32_t key;
    uint32_t pad04;
    Handler_140ddf4d0* val;
    Entry_140ddf4d0* next;
};

struct Table_140ddf4d0 {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler_140ddf4d0* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry_140ddf4d0* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry_140ddf4d0* pEntries;

    __forceinline bool EraseBucket(Entry_140ddf4d0* cur, uint32_t key, Handler_140ddf4d0** outVal) {
        Entry_140ddf4d0* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry_140ddf4d0* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry_140ddf4d0), next, sizeof(Entry_140ddf4d0));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf4d0
bool Table_140ddf4d0::UnregisterMessageHandler() {
    if (FUN_145ac6804 == 0) {
        FUN_141b10470(&FUN_145ac6804, FUN_142d40210, 0, 0);
    }
    uint32_t key = FUN_145ac6804;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    if (pEntries) {
        Entry_140ddf4d0* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler_140ddf4d0* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_140ddf4d0

// @f4 0x140ddf610
namespace f4m_140ddf610 {
class MovementMessagePlayIdle;

extern uint32_t FUN_142537fb0();    // MovementMessagePlayIdle::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf610
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessagePlayIdle>()
{
    uint32_t key = FUN_142537fb0();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddf610

// @f4 0x140ddf730
namespace f4m_140ddf730 {
class MovementMessageSetStaticPath;

extern uint32_t FUN_1425385a0();    // MovementMessageSetStaticPath::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf730
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageSetStaticPath>()
{
    uint32_t key = FUN_1425385a0();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddf730

// @f4 0x140ddf850
namespace f4m_140ddf850 {
extern "C" {
extern uint32_t FUN_145ac67fc;
extern const char FUN_142d401d0[];
void __fastcall FUN_141b10470(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler_140ddf850 {
    uint8_t pad00[0x18];
    Handler_140ddf850* pNext;
};

struct Entry_140ddf850 {
    uint32_t key;
    uint32_t pad04;
    Handler_140ddf850* val;
    Entry_140ddf850* next;
};

struct Table_140ddf850 {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler_140ddf850* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry_140ddf850* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry_140ddf850* pEntries;

    __forceinline bool EraseBucket(Entry_140ddf850* cur, uint32_t key, Handler_140ddf850** outVal) {
        Entry_140ddf850* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry_140ddf850* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry_140ddf850), next, sizeof(Entry_140ddf850));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf850
bool Table_140ddf850::UnregisterMessageHandler() {
    if (FUN_145ac67fc == 0) {
        FUN_141b10470(&FUN_145ac67fc, FUN_142d401d0, 0, 0);
    }
    uint32_t key = FUN_145ac67fc;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    if (pEntries) {
        Entry_140ddf850* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler_140ddf850* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_140ddf850

// @f4 0x140ddf990
namespace f4m_140ddf990 {
class MovementMessageWarpToLocation;

extern uint32_t FUN_142535840();    // MovementMessageWarpToLocation::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf990
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageWarpToLocation>()
{
    uint32_t key = FUN_142535840();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddf990

// @f4 0x140ddfab0
namespace f4m_140ddfab0 {
class MovementMessageWarpToMultiple;

extern uint32_t FUN_142535e20();    // MovementMessageWarpToMultiple::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddfab0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageWarpToMultiple>()
{
    uint32_t key = FUN_142535e20();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140ddfab0

// @f4 0x140ddfd70
namespace f4m_140ddfd70 {
extern const uint32_t DAT_143792c74;

// The fixed free list of handler wrappers at the start of the map.
struct HandlerFreeList {
	void* vtable;
	uint32_t lock;
	uint32_t pad0C;
	void* freeHead;
	uint8_t storage[0x200];

	HandlerFreeList* FUN_140de1700();
};

// Hash map of message handlers with inline storage for sixteen entries.
struct HandlerTable {
	uint64_t unk00;
	uint32_t unk08;
	uint32_t capacity;  // 0x0C
	uint32_t free;      // 0x10
	uint32_t good;      // 0x14
	const void* sentinel;  // 0x18
	uint8_t storage[0x180];
	void* entries;  // 0x1A0
};

struct ActorMovementMessageMap16 {
	HandlerFreeList freeList;
	HandlerTable handlers;  // 0x218

	ActorMovementMessageMap16* FUN_140ddfd70();
};

// Builds the free list, then an empty handler table.
ActorMovementMessageMap16* ActorMovementMessageMap16::FUN_140ddfd70()
{
	freeList.FUN_140de1700();
	handlers.capacity = 0;
	handlers.free = 0;
	handlers.good = 0;
	handlers.sentinel = &DAT_143792c74;
	handlers.entries = 0;
	return this;
}
}   // namespace f4m_140ddfd70

// @f4 0x140ddfdb0
namespace f4m_140ddfdb0 {
class Actor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<Actor*>: a BSTArray<Actor*, BSScrapArrayAllocator>.
class ActorPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ActorPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ActorPtrScrapArray* ActorPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(Actor*));
    return this;
}
}   // namespace f4m_140ddfdb0

// @f4 0x140ddfe20
namespace f4m_140ddfe20 {
void FUN_140de0880(void* apThis);

void* FUN_140ddfe20(void* apThis)
{
	FUN_140de0880(apThis);
	return apThis;
}
}   // namespace f4m_140ddfe20

// @f4 0x140ddfe40
namespace f4m_140ddfe40 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140ddfe40 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140ddfe40* FUN_140ddfe40(UnkObject_140ddfe40* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140ddfe40

// @f4 0x140ddfe70
namespace f4m_140ddfe70 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140ddfe70 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140ddfe70* FUN_140ddfe70(UnkObject_140ddfe70* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140ddfe70

// @f4 0x140ddfea0
namespace f4m_140ddfea0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140ddfea0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140ddfea0* FUN_140ddfea0(UnkObject_140ddfea0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140ddfea0

// @f4 0x140ddfed0
namespace f4m_140ddfed0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>: a BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>.
class AnimationSpeedInformationTypes_RequestedSpeedScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AnimationSpeedInformationTypes_RequestedSpeedScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AnimationSpeedInformationTypes_RequestedSpeedScrapArray* AnimationSpeedInformationTypes_RequestedSpeedScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 4  /* sizeof(AnimationSpeedInformationTypes::RequestedSpeed) */);
    return this;
}
}   // namespace f4m_140ddfed0

// @f4 0x140ddff40
namespace f4m_140ddff40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSObjectInstance>: a BSTArray<BGSObjectInstance, BSScrapArrayAllocator>.
class BGSObjectInstanceScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapArray* BGSObjectInstanceScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace f4m_140ddff40

// @f4 0x140ddffb0
namespace f4m_140ddffb0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140ddffb0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140ddffb0* FUN_140ddffb0(UnkObject_140ddffb0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140ddffb0

// @f4 0x140ddffe0
namespace f4m_140ddffe0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWantBlockChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const int& initial);
}   // namespace f4m_140ddffe0
