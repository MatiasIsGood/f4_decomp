// src/f4staging/f4blk_142800000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x14280a160
namespace f4m_14280a160 {
struct NiBound {
  float x, y, z, radius;
};
struct NiAVObject {
  char sceneState[0xb0];
  NiBound worldBound;
  char properties[0x48];
  union {
    unsigned __int64 flags;
    unsigned char flagBytes[8];
  };
  bool visible() const { return ((flags >> 40) & 1) == 0; }
};
struct CullManager;
extern NiAVObject *FUN_14280a5e0(unsigned);
extern void FUN_141cccc30(CullManager *, NiAVObject *, const NiBound &,
                          unsigned);
extern unsigned char DAT_14672228a;
extern BSSpinLock DAT_1467222a0;
extern void FUN_1400244d0(BSSpinLock *, unsigned);

static void queueObject(CullManager *manager, unsigned id) {
  NiAVObject *object = FUN_14280a5e0(id);
  if (object && !(object->flagBytes[0] & 1) && object->visible())
    FUN_141cccc30(manager, object, object->worldBound, 0);
}
struct CullEntry {
  NiAVObject *object;
  unsigned flags;
};
struct CullPage {
  CullEntry entries[512];
  CullPage *next;
  CullEntry *end() { return entries + 512; }
};
struct CullIterator {
  CullEntry *entry;
  CullPage *page;
  CullIterator(const CullIterator &it) : entry(it.entry), page(it.page) {}
  CullIterator(CullEntry *e, CullPage *p) : entry(e), page(p) {}
  void advance() {
    if (++entry >= page->end()) {
      page = page->next;
      if (page)
        entry = page->entries;
    }
  }
};
struct CullQueue {
  void *heap;
  CullPage *head, **link, *tail, *spare;
  CullEntry *back, *front;
  CullIterator end() const {
    CullEntry *e = back;
    if (tail && e >= tail->end() && tail->next)
      e = tail->next->entries;
    return CullIterator(e, 0);
  }
  CullIterator begin() const {
    return front == back ? end() : CullIterator(head ? front : 0, head);
  }
};
extern CullQueue *DAT_146722298;
struct IDIterator {
  unsigned *ptr;
  IDIterator(unsigned *p) : ptr(p) {}
  unsigned &operator*() const { return *ptr; }
  IDIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const IDIterator &other) const { return ptr != other.ptr; }
};
struct IDRange {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  IDIterator begin() const {
    return empty() ? 0 : static_cast<unsigned *>(storage.data);
  }
  IDIterator end() const {
    unsigned *p = 0;
    if (!empty())
      p = static_cast<unsigned *>(storage.data) + count.size;
    return p;
  }
};
extern IDRange DAT_1467222c0;
void FUN_14280a160(CullManager *manager) {
  FUN_1400244d0(&DAT_1467222a0, 0);
  const IDRange &ids = DAT_1467222c0;
  for (auto &&it = ids.begin(), &&end = ids.end(); it != end; ++it) {
    unsigned id = *it;
    unsigned group = id >> 24;
    if (!group || group == 0xfd) {
      queueObject(manager, id);
    } else {
      for (unsigned i = 1; i <= DAT_14672228a; ++i) {
        if (i != 0xfd) {
          id = (id & 0xffffff) | (i << 24);
          queueObject(manager, id);
        }
      }
    }
  }
  long *count = (long*)&DAT_1467222a0.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    DAT_1467222a0.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else
    _InterlockedDecrement(count);
  CullQueue *queue = DAT_146722298;
  if (queue) {
    CullIterator cursor = queue->begin(), stop = queue->end();
    for (; cursor.entry != stop.entry; cursor.advance()) {
      CullEntry &item = *cursor.entry;
      if (item.object->visible())
        FUN_141cccc30(manager, item.object, item.object->worldBound,
                      item.flags);
    }
  }
}
}   // namespace f4m_14280a160

// @f4 0x14280a3c0
namespace f4m_14280a3c0 {
struct Target {
    char objectHeader[0xb0];
    char data[0x58];
    uint8_t flags;
};

// A BSTArray<uint32_t> of form identifiers.
struct HandleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    struct iterator {
        uint32_t* current;

        iterator(uint32_t* current) : current(current) {}
        uint32_t& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };

    iterator begin() const
    {
        return iterator(base.size == 0 ? 0 : static_cast<uint32_t*>(allocator.data));
    }
    iterator end() const
    {
        return iterator(base.size == 0 ? 0 : static_cast<uint32_t*>(allocator.data) + base.size);
    }
};

struct PendingEntry {
    Target* target;
    uint32_t value;
};

struct PendingBlock {
    PendingEntry entries[0x200];
    PendingBlock* next;
};

// A queue of entries kept in a chain of fixed-size blocks.
struct PendingQueue {
    void* allocator;
    PendingBlock* headBlock;
    void* reserved10;
    PendingBlock* firstBlock;
    void* reserved20;
    PendingEntry* tail;
    PendingEntry* head;

    struct iterator {
        PendingEntry* current;
        PendingBlock* block;

        iterator(PendingEntry* current, PendingBlock* block) : current(current), block(block) {}
        iterator& operator++()
        {
            ++current;
            if (current >= block->entries + 0x200) {
                block = block->next;
                if (block) {
                    current = block->entries;
                }
            }
            return *this;
        }
    };

    PendingEntry* Normalize(PendingEntry* entry)
    {
        if (firstBlock && entry >= firstBlock->entries + 0x200 && firstBlock->next) {
            entry = firstBlock->next->entries;
        }
        return entry;
    }

    iterator begin()
    {
        return head == tail ? iterator(Normalize(tail), 0) : iterator(headBlock ? head : 0, headBlock);
    }
    PendingEntry* end() { return Normalize(tail); }
};

extern PendingQueue* DAT_146722280;
extern uint8_t DAT_14672228a;
extern BSSpinLock DAT_1467222a0;
extern HandleArray DAT_1467222d8;

Target* FUN_14280a5e0(uint32_t formID);
void FUN_141cccc30(void* owner, Target* target, void* data, uint32_t value);

// Adds every pre-culled object, and every object still pending, to the rain culling group.
void FUN_14280a3c0(void* owner)
{
    DAT_1467222a0.Lock();
    HandleArray::iterator handle = DAT_1467222d8.begin();
    HandleArray::iterator handlesEnd = DAT_1467222d8.end();
    for (HandleArray::iterator& cursor = handle; cursor != handlesEnd; ++cursor) {
        uint32_t formID = *cursor;
        uint32_t fileIndex = formID >> 24;
        if (fileIndex == 0 || fileIndex == 0xfd) {
            Target* target = FUN_14280a5e0(formID);
            if (target && !(target->flags & 1)) {
                FUN_141cccc30(owner, target, target->data, 0);
            }
        } else {
            for (uint32_t index = 1; index <= DAT_14672228a; ++index) {
                if (index != 0xfd) {
                    formID = (formID & 0xffffff) | (index << 24);
                    Target* target = FUN_14280a5e0(formID);
                    if (target && !(target->flags & 1)) {
                        FUN_141cccc30(owner, target, target->data, 0);
                    }
                }
            }
        }
    }

    DAT_1467222a0.Unlock();

    PendingQueue* queue = DAT_146722280;
    if (queue) {
        PendingQueue::iterator it = queue->begin();
        PendingEntry* last = queue->end();
        for (; it.current != last; ++it) {
            FUN_141cccc30(owner, it.current->target, it.current->target->data, it.current->value);
        }
    }
}
}   // namespace f4m_14280a3c0

// @f4 0x14280a690
namespace f4m_14280a690 {
extern unsigned char DAT_1438c78dc[];
extern unsigned char DAT_1438c78e8[];
extern unsigned char DAT_1438c78f8[];
extern unsigned char DAT_1438c7938[];
extern unsigned char DAT_1438c7958[];
extern unsigned char DAT_1467222f0[];
extern unsigned char DAT_1467222f4[];
void FUN_1400244d0(__int64, int);
__int64 FUN_1400a79b0(__int64, __int64, int, __int64, __int64, __int64);
void FUN_1400b3e50(__int64);
void FUN_141b107a0(__int64, int, int);

void FUN_14280a690(int a0)
{
    unsigned int v1002;
    __int64 v1003;
    unsigned int v1004;
    __int64 v1018;
    unsigned int v1019;
    unsigned int v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    int v_lh2;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    unsigned int v1044;
    unsigned int v1058;
    int v_lh3;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1069;
    __int64 v1078;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned char v1102;
    unsigned int v1111;
    unsigned int v1112;
    char v_lh1;
    __int64 t31;
    int v_w_rax;
    __int64 t35;
    int t37;
    v1002 = (unsigned int)((unsigned int)(a0));
    v1003 = (__int64)((__int64)DAT_1467222f0);
    v1004 = (unsigned int)((unsigned int)0);
    FUN_1400244d0((__int64)(v1003), (int)((int)(v1004)));
    v1018 = (__int64)((__int64)&v_lh2);
    v1019 = (unsigned int)((unsigned int)0);
    v1020 = (unsigned int)(v1002);
    FUN_141b107a0((__int64)(v1018), (int)((int)(v1020)), (int)((int)(v1019)));
    v1034 = (__int64)((__int64)(*(__int64*)DAT_1438c78f8));
    if (v1034 != (__int64)0) {
        v1035 = (unsigned int)((int)(*(int*)DAT_1438c78dc));
        v1036 = (unsigned int)(v_lh2);
        v1037 = (unsigned int)(v1035 - (unsigned int)1);
        v1038 = (__int64)(v1037 & v1036);
        v1039 = (__int64)(v1038 << (unsigned char)5);
        v1040 = (__int64)(v1039 + v1034);
        if (v1040 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1040) + 24) != (__int64)0) {
                v1041 = (__int64)((__int64)(*(__int64*)DAT_1438c78e8));
                L14280a6f6:;
                if ((int)*(int*)((char*)(v1040)) != (int)(v1002)) {
                    v1040 = (__int64)(*(__int64*)((char*)(v1040) + 24));
                    if (v1040 == (__int64)0) goto L14280a79f;
                    if (v1040 != v1041) goto L14280a6f6;
                    goto L14280a79f;
                }
                v1042 = (__int64)((__int64)&v_lh3);
                v1043 = (unsigned int)((unsigned int)0);
                v1044 = (unsigned int)(v1002);
                FUN_141b107a0((__int64)(v1042), (int)((int)(v1044)), (int)((int)(v1043)));
                v1058 = (unsigned int)(v_lh3);
                v1059 = (__int64)((__int64)(*(__int64*)DAT_1438c7958));
                v1060 = (__int64)((__int64)&v_lh1);
                v1061 = (__int64)((__int64)&a0);
                v1062 = (__int64)((__int64)DAT_1438c7938);
                v1063 = (__int64)((__int64)&a0);
                v1064 = (unsigned int)(v1058);
                v1069 = (__int64)FUN_1400a79b0((__int64)(v1062), (__int64)(v1059), (int)((int)(v1064)), (__int64)(v1061), (__int64)(v1063), (__int64)(v1060));
                if ((unsigned char)(v1069) == (unsigned char)0) {
                    do {
                        v1078 = (__int64)((__int64)DAT_1438c7938);
                        FUN_1400b3e50((__int64)(v1078));
                        v1092 = (__int64)((__int64)(*(__int64*)DAT_1438c7958));
                        v1093 = (__int64)((__int64)&v_lh1);
                        v1094 = (__int64)((__int64)&a0);
                        v1095 = (__int64)((__int64)&a0);
                        v1096 = (__int64)((__int64)DAT_1438c7938);
                        v1097 = (unsigned int)(v1058);
                        v1102 = (unsigned char)FUN_1400a79b0((__int64)(v1096), (__int64)(v1092), (int)((int)(v1097)), (__int64)(v1095), (__int64)(v1094), (__int64)(v1093));
                    } while (v1102 == (unsigned char)0);
                }
            }
        }
    }
    L14280a79f:;
    v1111 = (unsigned int)((int)(*(int*)DAT_1467222f4));
    v1112 = (unsigned int)(v1111 + (unsigned int)(-1));
    if (v1112 == (unsigned int)0) {
        *(int*)DAT_1467222f0 = (int)(v1112);
        _mm_mfence();
        t31 = (__int64)((__int64)DAT_1467222f4);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t31), (long)((int)(v1112)), (long)((int)(v1111)));
        (int)((int)(v1111)); return;
    }
    t35 = (__int64)((__int64)DAT_1467222f4);
    t37 = (int)_InterlockedDecrement((long*)(t35));
    (int)((int)(v1111));
}
}   // namespace f4m_14280a690

// @f4 0x14280a7e0
namespace f4m_14280a7e0 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t threadId);
extern "C" void FUN_14280b290(void* self, void* out);
extern "C" void FUN_14280b180(void* self, void* out);
extern "C" void FUN_1400b3790(void* self, void* other);
extern "C" void FUN_1427b5920(void* self, void* other);

extern "C" BSSpinLock DAT_1467222f0;
extern "C" volatile long DAT_1467222f4;
extern "C" uint8_t DAT_1438c78d8;
extern "C" uint8_t DAT_1438c7908;
extern "C" uint8_t* DAT_1438c7958;
extern "C" uint32_t DAT_1438c793c;
extern "C" uint32_t DAT_1438c7940;
extern "C" uint32_t DAT_1438c7944;
extern "C" uint8_t* DAT_1438c7988;
extern "C" uint32_t DAT_1438c796c;
extern "C" uint32_t DAT_1438c7970;
extern "C" uint32_t DAT_1438c7974;

struct Entry_14280a7e0 {
    uint8_t unk00[8];
    void* ptr;
};

extern "C" void FUN_14280a7e0()
{
    FUN_1400244d0(&DAT_1467222f0, 0);

    uint8_t local30;
    uint8_t local38;
    FUN_14280b290(&DAT_1438c78d8, &local30);
    FUN_14280b180(&DAT_1438c7908, &local38);

    uint8_t* rbx = DAT_1438c7958;
    uint32_t edi;
    if (rbx != nullptr) {
        edi = DAT_1438c793c;
        if (edi != 0) {
            do {
                --edi;
                Entry_14280a7e0* e = reinterpret_cast<Entry_14280a7e0*>(rbx);
                if (e->ptr != nullptr) {
                    FUN_1400b3790(e, e);
                    e->ptr = nullptr;
                }
                rbx += 0x10;
            } while (edi != 0);
            edi = DAT_1438c793c;
        }
    } else {
        edi = 0;
        DAT_1438c793c = 0;
    }
    DAT_1438c7940 = edi;
    DAT_1438c7944 = edi;

    rbx = DAT_1438c7988;
    if (rbx != nullptr) {
        edi = DAT_1438c796c;
        if (edi != 0) {
            do {
                --edi;
                Entry_14280a7e0* e = reinterpret_cast<Entry_14280a7e0*>(rbx);
                if (e->ptr != nullptr) {
                    FUN_1427b5920(e, e);
                    e->ptr = nullptr;
                }
                rbx += 0x10;
            } while (edi != 0);
            edi = DAT_1438c796c;
        }
    } else {
        edi = 0;
        DAT_1438c796c = 0;
    }
    DAT_1438c7970 = edi;
    DAT_1438c7974 = edi;

    long eax = DAT_1467222f4;
    long ecx = eax - 1;
    if (ecx == 0) {
        DAT_1467222f0.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1467222f4, 0, eax);
    } else {
        _InterlockedDecrement(&DAT_1467222f4);
    }
}
}   // namespace f4m_14280a7e0

// @f4 0x14280a910
namespace f4m_14280a910 {
// A node of the chained hash table: key, padding, next link.  src: reasoned name
struct Node {
    uint32_t key;    // +0
    uint32_t pad;    // +4
    Node*    next;   // +8
};

// Callback record invoked with the lookup result.  src: reasoned name
struct Handler {
    void (*fn)(void*, bool);
    void* ctx;
};

extern "C" Node*    DAT_1438c7958;
extern "C" uint32_t DAT_1438c793c;
extern "C" Node*    DAT_1438c7948;

void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t seed);

// Looks the key up in the global hash table and reports the outcome to the
// handler's callback.  src: reasoned name
int FUN_14280a910(void* unused, uint32_t key, Handler* h)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Node* found = NULL;
    Node* base = DAT_1438c7958;
    if (base) {
        Node* bucket = (Node*)((char*)base +
            ((uint64_t)hash & (uint64_t)(DAT_1438c793c - 1)) * 16);
        if (bucket && bucket->next) {
            Node* end = DAT_1438c7948;
            Node* p = bucket;
            do {
                if (p->key == key) {
                    found = p;
                    break;
                }
                p = p->next;
            } while (p != NULL && p != end);
        }
    }

    h->fn(h->ctx, found != NULL);
    return 1;
}
}   // namespace f4m_14280a910

// @f4 0x14280a9a0
namespace f4m_14280a9a0 {
struct Pair_14280a9a0 {
    void* first;
    void* second;
};
void* FUN_14280a910(void* a, uint32_t id, Pair_14280a9a0* pair);

// Calls FUN_14280a910 with a null first argument, the id and a copy of the pair.
void* FUN_14280a9a0(uint32_t id, const Pair_14280a9a0* pair)
{
    Pair_14280a9a0 copy = *pair;
    return FUN_14280a910(0, id, &copy);
}
}   // namespace f4m_14280a9a0

// @f4 0x14280a9e0
namespace f4m_14280a9e0 {
// An entry of the engine's chained hash map.  src: reasoned name (the table's find code)
struct HashEntry {
    uint64_t key;
    HashEntry* next;
};

// The map's storage.  src: reasoned name (the table's find code)
extern HashEntry* DAT_1438c7988;    // bucket array
extern uint32_t DAT_1438c796c;      // bucket count
extern HashEntry* DAT_1438c7978;    // end-of-chain marker

// src: reasoned name (the map's find code): a callable and its context.
struct Visitee {
    void (*invoke)(void* context, bool found);
    void* context;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

int32_t FUN_14280a9e0(uint64_t unused, uint64_t key, Visitee* visitee)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    HashEntry* found = 0;
    if (DAT_1438c7988) {
        HashEntry* entry = (HashEntry*)((char*)DAT_1438c7988
            + ((uint64_t)(hash & (DAT_1438c796c - 1)) << 4));
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_1438c7978);
        }
    }

    visitee->invoke(visitee->context, found != 0);
    return 1;
}
}   // namespace f4m_14280a9e0

// @f4 0x14280aa70
namespace f4m_14280aa70 {
struct Pair_14280aa70 {
    void* first;
    void* second;
};
void* FUN_14280a9e0(void* a, void* b, Pair_14280aa70* pair);

// Calls FUN_14280a9e0 with a null first argument and a copy of the pair.
void* FUN_14280aa70(void* b, const Pair_14280aa70* pair)
{
    Pair_14280aa70 copy = *pair;
    return FUN_14280a9e0(0, b, &copy);
}
}   // namespace f4m_14280aa70

// @f4 0x14280ac10
namespace f4m_14280ac10 {
extern "C" {
    typedef void (__fastcall *FUN_VTABLE_ENTRY)(void* self, uint8_t param);
}

int32_t FUN_14280ac10(void* param_rdi, void* param_rsi, void** param_r8)
{
    void** vtable_ptr = (void**)param_r8;
    FUN_VTABLE_ENTRY func = (FUN_VTABLE_ENTRY)(*vtable_ptr);
    
    void* param_r8_8 = *(void**)((uint8_t*)param_r8 + 8);
    func(param_r8_8, 1);
    
    return 1;
}
}   // namespace f4m_14280ac10

// @f4 0x14280ac30
namespace f4m_14280ac30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

typedef void (*Callback2V)(uint64_t, uint8_t);

// <lambda_21e585828bb4d80b34152a75e924ab47>::<helper_func_cdecl> in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): <lambda_21e585828bb4d80b34152a75e924ab47>::<helper_func_cdecl>)
uint64_t FUN_14280ac30(uint64_t argument1,uint64_t *argument2)
{
  uint64_t pair[2] = { argument2[0], argument2[1] };
  ((Callback2V)pair[0])(pair[1], (uint8_t)1);
  return 1;
}
}   // namespace f4m_14280ac30

// @f4 0x14280ac60
namespace f4m_14280ac60 {
extern "C" {
    typedef void (__fastcall *FUN_VTABLE_ENTRY)(void* self, uint8_t param);
}

int32_t FUN_14280ac60(void* param_rdi, void* param_rsi, void** param_r8)
{
    void** vtable_ptr = (void**)param_r8;
    FUN_VTABLE_ENTRY func = (FUN_VTABLE_ENTRY)(*vtable_ptr);
    
    void* param_r8_8 = *(void**)((uint8_t*)param_r8 + 8);
    func(param_r8_8, 1);
    
    return 1;
}
}   // namespace f4m_14280ac60

// @f4 0x14280ac80
namespace f4m_14280ac80 {
typedef void (*Callback2V)(uint64_t, uint8_t);

uint64_t FUN_14280ac80(uint64_t argument1,uint64_t *argument2)
{
  uint64_t pair[2] = { argument2[0], argument2[1] };
  ((Callback2V)pair[0])(pair[1], (uint8_t)1);
  return 1;
}
}   // namespace f4m_14280ac80

// @f4 0x14280acd0
namespace f4m_14280acd0 {
struct NiBound
{
    uint32_t data; // +0x0
};

struct NiObject
{
    uint8_t pad0[0xb0]; // +0x0
    NiBound bound; // +0xb0
    uint8_t pad1[0x54]; // +0xb4
    uint64_t flags; // +0x108
};

struct Capture
{
    void* primary; // +0x0
    void* secondary; // +0x8
};

void* FUN_14280a5e0(uint32_t id);
void FUN_141cccc30(void* group, void* object, const NiBound* bound, uint32_t zero);
void FUN_14280a690(uint32_t id);

void FUN_14280acd0(Capture* capture, uint32_t id)
{
    NiObject* object = (NiObject*)FUN_14280a5e0(id);
    if (object != 0 && (*(uint8_t*)((uint8_t*)object + 0x108) & 1) == 0)
    {
        uint64_t state = object->flags;
        if ((~(uint64_t)(state >> 0x28) & 1) != 0)
        {
            FUN_141cccc30(capture->primary, object, &object->bound, 0);
        }
        else
        {
            FUN_141cccc30(capture->secondary, object, &object->bound, 0);
        }
        FUN_14280a690(id);
    }
}
}   // namespace f4m_14280acd0

// @f4 0x14280ad50
namespace f4m_14280ad50 {
struct Entry14280ad50 {
    uint8_t unk000[0xb0];
    uint8_t data[0x58];
    union {
        uint64_t flags;
        struct {
            uint8_t disabled : 1;
        } bits;
    };
};

struct Manager14280ad50;

Entry14280ad50* FUN_14280a5e0(uint32_t id);
void FUN_141cccc30(Manager14280ad50* manager, Entry14280ad50* entry, void* data, void* extra);

// Passes the entry for an id on to the manager unless one of its two disabling flags is set.
void FUN_14280ad50(Manager14280ad50** manager, uint32_t id)
{
    Entry14280ad50* entry = FUN_14280a5e0(id);
    if (entry && !entry->bits.disabled) {
        bool visible = !((entry->flags >> 40) & 1);
        if (visible)
            FUN_141cccc30(*manager, entry, entry->data, nullptr);
    }}
}   // namespace f4m_14280ad50

// @f4 0x14280adc0
namespace f4m_14280adc0 {
struct Item_14280adc0 {
    char pad00[0xb0];
    char transform[0x58];  // B0
    uint8_t flags;         // 108
};
struct Object_14280adc0 {
    void* scene;
};
Item_14280adc0* FUN_14280a5e0(uint32_t id);
void FUN_141cccc30(void* scene, Item_14280adc0* item, void* transform, void* extra);

// Adds the item for id to the object's scene (FUN_141cccc30) unless its flag bit 0 is set.
void FUN_14280adc0(Object_14280adc0* object, uint32_t id)
{
    Item_14280adc0* item = FUN_14280a5e0(id);
    if (item && !(item->flags & 1)) {
        FUN_141cccc30(object->scene, item, item->transform, 0);
    }
}
}   // namespace f4m_14280adc0

// @f4 0x14280ae00
namespace f4m_14280ae00 {
struct ScatterTableEntry14280ae00
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry14280ae00* next;
};

struct ScatterTable14280ae00
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14280ae00* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_14280ae00(ScatterTable14280ae00* table, ScatterTableEntry14280ae00* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14280ae00* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14280ae00* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14280ae00* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14280ae00

// @f4 0x14280aec0
namespace f4m_14280aec0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RefObj_14075ee30 {
    virtual ~RefObj_14075ee30();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_14075ee30 {
    RefObj_14075ee30* ptr;

    __forceinline ~NiPtr_14075ee30() {
        RefObj_14075ee30* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_14075ee30 {
    uint32_t key;
    NiPtr_14075ee30 value;
    ScatterEntry_14075ee30* next;

    __forceinline ~ScatterEntry_14075ee30() {
        next = 0;
    }
};

struct AlwaysMatch_14075ee30 {};

struct ScatterTable_14075ee30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14075ee30* sentinel;

    bool ConditionalRemoveAt_14280aec0(ScatterEntry_14075ee30* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_14075ee30* pred);
};

// src: PC_PDB_2019 0x14280aec0
bool ScatterTable_14075ee30::ConditionalRemoveAt_14280aec0(ScatterEntry_14075ee30* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_14075ee30* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14075ee30* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14075ee30* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_14075ee30* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14075ee30();
                    } else {
                        cur->~ScatterEntry_14075ee30();
                        memcpy_s(cur, sizeof(ScatterEntry_14075ee30), next, sizeof(ScatterEntry_14075ee30));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14280aec0

// @f4 0x14280afe0
namespace f4m_14280afe0 {
struct ScatterTableEntry14280afe0
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry14280afe0* next;
};

struct ScatterTable14280afe0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14280afe0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_14280afe0(ScatterTable14280afe0* table, ScatterTableEntry14280afe0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14280afe0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14280afe0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14280afe0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14280afe0
