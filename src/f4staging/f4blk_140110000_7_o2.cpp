// src/f4staging/f4blk_140110000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x140117d00
namespace f4m_140117d00 {
extern "C" void* DAT_145aa4388;
extern "C" int FUN_1401204b0(void* self, void** out);

struct Cls_140117d00 {
    uint8_t unk00[0xfc0];
    uint8_t unk_fc0[0x18];
    uint8_t unk_ff8[0x18];
};

extern "C" uint8_t FUN_140117d00(Cls_140117d00* self, uint8_t flag)
{
    uint8_t result = 0;
    if (flag) {
        void* rax = DAT_145aa4388;
        if (rax != nullptr && (*(reinterpret_cast<uint8_t*>(rax) + 0xe02) & 0x40) != 0) {
            return 1;
        }
        result = 0;
    }
    uint8_t* out = &result;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0xfc0;
    void* slot = out;
    if (FUN_1401204b0(base, &slot) == 1) {
        FUN_1401204b0(base + 0x18, &slot);
    }
    return result;
}
}   // namespace f4m_140117d00

// @f4 0x140117d80
namespace f4m_140117d80 {
class BSFixedString { public: const char* data; };
class TESFile;
class BSScrapArrayAllocator { public: void Deallocate(); void* heap; void* data; uint32_t capacity; };

extern const void* DAT_142c4a948[];   // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void* DAT_142c49db8[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void* DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable

struct PluginsFunctor { const void* const* vtable; void* allocator; };

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
extern void FUN_141b41e60(BSFixedString*);
extern bool FUN_141b10d50(BSTArrayBase*, PluginsFunctor&, unsigned, unsigned);
extern void FUN_140046610(void*, bool);
extern const char* FUN_141b41fe0(const BSFixedString*);
extern const char* FUN_14292bca0(unsigned);
extern unsigned FUN_14292ba90();
extern const char* FUN_14292bb30(unsigned);
extern bool FUN_140131f50(const TESFile*);
extern void FUN_140132020(TESFile*, bool);
extern bool FUN_14012f7e0(TESFile*, void*, bool);
extern void FUN_14012b960(void*, void*, void*);
extern bool FUN_140130310(TESFile*);
extern void FUN_141b0f450(char*, unsigned*);
extern void FUN_141b0f2e0(void*, void*, bool);
extern void* FUN_141b0efd0(void*, unsigned __int64, unsigned, bool);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_140116460(void*);
extern unsigned FUN_141b10d80(BSTArrayBase*, PluginsFunctor&, unsigned, unsigned);

struct HeapPtrArray { BSTArrayHeapAllocator a; BSTArrayBase b; };
struct ScrapPtrArray { BSScrapArrayAllocator a; BSTArrayBase b; };

class TESDataHandler {
public:
    char pad[0xfb0];
    BSSimpleList<TESFile*> listFiles;
    bool SortAndLoadPluginsFromPluginsFile(bool abSortOnly);
};
extern TESDataHandler* DAT_1458cf080;

static __forceinline void InitHeap(HeapPtrArray& h) {
    FUN_141b10fd0(&h.a);
    FUN_141b10d00(&h.b);
    PluginsFunctor f; f.vtable = DAT_142c4a948; f.allocator = &h.a;
    FUN_141b10d50(&h.b, f, 32, 8);
}
static __forceinline void InitScrap(ScrapPtrArray& s) {
    s.a.heap = 0; s.a.data = 0; s.a.capacity = 0;
    FUN_141b10d00(&s.b);
    PluginsFunctor f; f.vtable = DAT_142c49db8; f.allocator = &s.a;
    FUN_141b10d50(&s.b, f, 32, 8);
}
static __forceinline void ScrapPush(ScrapPtrArray& s, TESFile* v) {
    PluginsFunctor f; f.vtable = DAT_142c49db8; f.allocator = &s.a;
    unsigned idx = FUN_141b10d80(&s.b, f, s.a.capacity, 8);
    f.vtable = DAT_142c496c8;
    if (idx != 0xffffffff) {
        TESFile** p = &((TESFile**)s.a.data)[idx];
        if (p) *p = v;
    }
}
static __forceinline bool ScrapHas(ScrapPtrArray& s, TESFile* v) {
    unsigned idx = 0xffffffff;
    for (unsigned i = 0; i < s.b.size; ++i) {
        if (idx != 0xffffffff) break;
        if (((TESFile**)s.a.data)[i] == v) idx = i;
    }
    return idx != 0xffffffff;
}


// Array iterators are one-member classes, as in the engine's containers.
template <class T> struct Iter { T* p; };

static __forceinline BSFixedString* Begin(HeapPtrArray& h) {
    BSFixedString* p = (BSFixedString*)h.a.data;
    if (!h.b.size) p = 0;
    return p;
}
static __forceinline BSFixedString* End(HeapPtrArray& h) {
    BSFixedString* p;
    if (!h.b.size) p = 0; else p = (BSFixedString*)h.a.data + h.b.size;
    return p;
}
static __forceinline TESFile** Begin(ScrapPtrArray& h) {
    TESFile** p = (TESFile**)h.a.data;
    if (!h.b.size) p = 0;
    return p;
}
static __forceinline TESFile** End(ScrapPtrArray& h) {
    TESFile** p;
    if (!h.b.size) p = 0; else p = (TESFile**)h.a.data + h.b.size;
    return p;
}
static __forceinline void DestroyRange(BSFixedString* p, unsigned n) {
    for (unsigned i = 0; i < n; ++i) FUN_141b41e60(&p[i]);
}
static __forceinline BSSimpleList<TESFile*>* InitNode(BSSimpleList<TESFile*>* n, TESFile* const& item) {
    n->m_item = item;
    n->m_pkNext = 0;
    return n;
}
static __forceinline void AddHead(BSSimpleList<TESFile*>& list, TESFile* const& item) {
    if (list.m_item) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        BSSimpleList<TESFile*>* node = (BSSimpleList<TESFile*>*)FUN_141b0efd0(DAT_1438cc980, 16, 0, false);
        node = node ? InitNode(node, list.m_item) : 0;
        node->m_pkNext = list.m_pkNext;
        list.m_pkNext = node;
        list.m_item = item;
    } else {
        list.m_item = item;
    }
}
static __forceinline TESFile* FindFile(BSSimpleList<TESFile*>* list, const char* name) {
    TESFile* file = 0;
    BSSimpleList<TESFile*>* node = list;
    if (!name) return 0;
    for (; node && node->m_item; node = node->m_pkNext) {
        TESFile* cur = node->m_item;
        if (!_stricmp(name, (const char*)cur + 0x70)) { file = cur; break; }
    }
    return file;
}

// src: PC_PDB_2019 0x140117d80
bool TESDataHandler::SortAndLoadPluginsFromPluginsFile(bool abSortOnly) {
    bool result = false;
    ScrapPtrArray loadOrder, sorted;
    HeapPtrArray allFiles, plugins;
    InitHeap(allFiles);
    FUN_140046610(&allFiles, false);
    InitHeap(plugins);
    if (!abSortOnly) FUN_140046610(&plugins, true);

    InitScrap(sorted);
    {
        Iter<BSFixedString> it; it.p = Begin(allFiles);
        Iter<BSFixedString> end; end.p = End(allFiles);
        for (; it.p != end.p; ++it.p) {
            const char* name = FUN_141b41fe0(it.p);
            TESFile* file = FindFile(&DAT_1458cf080->listFiles, name);
            if (file && FUN_140130310(file)) {
                ScrapPush(sorted, file);
                if (!abSortOnly) {
                    HeapPtrArray& p = plugins;
                    unsigned idx = 0xffffffff;
                    for (unsigned i = 0; i < p.b.size; ++i) {
                        if (idx != 0xffffffff) break;
                        if (((const void**)p.a.data)[i] == *(const void**)it.p) idx = i;
                    }
                    if (idx != 0xffffffff) { FUN_140132020(file, true); result = true; }
                }
            }
        }
    }
    InitScrap(loadOrder);
    for (unsigned i = 0; i < 7; ++i) {
        const char* name = FUN_14292bca0(i);
        TESFile* file = FindFile(&listFiles, name);
        if (file) {
            if (!abSortOnly) FUN_140132020(file, true);
            ScrapPush(loadOrder, file);
        }
    }
    for (unsigned i = 0; i < FUN_14292ba90(); ++i) {
        const char* name = FUN_14292bb30(i);
        TESFile* file = FindFile(&listFiles, name);
        if (file) {
            if (!abSortOnly) FUN_140132020(file, true);
            ScrapPush(loadOrder, file);
        }
    }
    {
        Iter<TESFile*> it; it.p = Begin(sorted);
        Iter<TESFile*> end; end.p = End(sorted);
        for (; it.p != end.p; ++it.p) {
            TESFile* f = *it.p;
            if (f && FUN_140131f50(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
        }
    }
    for (BSSimpleList<TESFile*>* n = &DAT_1458cf080->listFiles; n; n = n->m_pkNext) {
        TESFile* f = n->m_item;
        if (!f) break;
        if (FUN_140131f50(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
    }
    {
        Iter<TESFile*> it; it.p = Begin(sorted);
        Iter<TESFile*> end; end.p = End(sorted);
        for (; it.p != end.p; ++it.p) {
            TESFile* f = *it.p;
            if (f && !FUN_140131f50(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
        }
    }
    for (BSSimpleList<TESFile*>* n = &DAT_1458cf080->listFiles; n; n = n->m_pkNext) {
        TESFile* f = n->m_item;
        if (!f) break;
        if (!FUN_140131f50(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
    }
    TESDataHandler* dh = DAT_1458cf080;
    while (dh->listFiles.m_pkNext) {
        BSSimpleList<TESFile*>* head = dh->listFiles.m_pkNext;
        BSSimpleList<TESFile*>* next = head->m_pkNext;
        head->m_pkNext = 0;
        BSSimpleList<TESFile*>* tail = dh->listFiles.m_pkNext;
        if (tail) {
            FUN_14012b960(tail, 0, 0);
            if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, tail, false);
        }
        dh->listFiles.m_pkNext = next;
    }
    dh->listFiles.m_item = 0;
    for (int i = (int)loadOrder.b.size - 1; i >= 0; --i) {
        TESFile*& file = ((TESFile**)loadOrder.a.data)[i];
        if (file) AddHead(dh->listFiles, file);
    }
    FUN_140116460(DAT_1458cf080);
    {
        BSSimpleList<TESFile*>* list = &DAT_1458cf080->listFiles;
        BSSimpleList<TESFile*>* n = list;
        if (n) {
            while (n->m_pkNext || n->m_item) {
                FUN_14012f7e0(n->m_item, list, false);
                n = n->m_pkNext;
                if (!n) break;
            }
        }
    }
    if (loadOrder.a.data) { loadOrder.a.Deallocate(); loadOrder.b.size = 0; }
    FUN_141b10fc0(&loadOrder.b);
    if (sorted.a.data) { sorted.a.Deallocate(); sorted.b.size = 0; }
    FUN_141b10fc0(&sorted.b);
    if (BSFixedString* p = (BSFixedString*)plugins.a.data) {
        DestroyRange(p, plugins.b.size);
        plugins.a.Deallocate(); plugins.b.size = 0;
    }
    FUN_141b10fc0(&plugins.b);
    FUN_141b11250(&plugins.a);
    if (BSFixedString* p = (BSFixedString*)allFiles.a.data) {
        DestroyRange(p, allFiles.b.size);
        allFiles.a.Deallocate(); allFiles.b.size = 0;
    }
    FUN_141b10fc0(&allFiles.b);
    FUN_141b11250(&allFiles.a);
    return result;
}
}   // namespace f4m_140117d80
