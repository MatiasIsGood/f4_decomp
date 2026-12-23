// src/f4staging/f4blk_142470000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142472350
namespace f4m_142472350 {
extern void FUN_14246e3a0(void *self, void *storage, unsigned __int64 start, unsigned __int64 end);
extern void FUN_14246d190(void *self, void const *pheapAddr, unsigned __int64 newSize);
extern void FUN_14246d250(void *self, void const *pheapAddr, unsigned __int64 newSize);
extern void FUN_14210ecb0(void *self);
extern void FUN_14210ec90(void *self);
extern void FUN_14233f2d0(void *self, void *other);
extern void FUN_14233f900(void *self);

namespace Scaleform {
namespace Render {

struct NTSObj {
    void *vtbl;
    unsigned RefCount;
};

extern char DAT_143873020[];

struct HMatrix {
    void **pHeader;
    HMatrix() : pHeader((void **)DAT_143873020) {}
    ~HMatrix() { if (pHeader != (void **)DAT_143873020) FUN_14233f900(*pHeader); }
    void assign(const HMatrix &o) { FUN_14233f2d0(this, (void *)&o); }
};

struct TmpTextMeshEntry {
    unsigned short Type;
    unsigned short Flags;
    unsigned pad4;
    unsigned Data;
    unsigned pad12;
    void *pFill;
    unsigned __int64 a;
    unsigned __int64 b;
    unsigned __int64 c;
};

struct TmpTextLayer {
    unsigned a;
    unsigned b;
    unsigned c;
    NTSObj *pObj;
};

struct TextMeshEntry {
    unsigned short Type;
    unsigned short Flags;
    unsigned Data;
    NTSObj *pFill;
    unsigned __int64 x;
    unsigned __int64 y;
    unsigned __int64 z;
    TextMeshEntry() : pFill(0) {}
    static void *operator new(unsigned __int64, void *p) { return p; }
    static void operator delete(void *, void *) {}
};

struct TextMeshLayer {
    unsigned a;
    unsigned b;
    unsigned c;
    void *pTex;
    unsigned __int64 d;
    unsigned __int64 e;
    HMatrix M;
    NTSObj *pObj;
    float Alpha;
    TextMeshLayer() : pTex(0), d(0), e(0), pObj(0) {}
    static void *operator new(unsigned __int64, void *p) { return p; }
    static void operator delete(void *, void *) {}
};

template<class T, int Sh> struct ArrayPaged {
    void *pHeap;
    unsigned __int64 Size;
    unsigned __int64 n1;
    unsigned __int64 n2;
    T **Pages;
    T &operator[](unsigned __int64 i) const { return Pages[i >> Sh][i & ((1 << Sh) - 1)]; }
};

__forceinline void SetP(NTSObj *&slot, NTSObj *np) { if (slot) FUN_14210ecb0(slot); slot = np; }
__forceinline void SetV(void *&slot, void *np) { if (slot) FUN_14210ec90(slot); slot = np; }
struct TmpTextStorage {
    char pad[0x28];
    ArrayPaged<TmpTextMeshEntry, 6> Entries;
    ArrayPaged<TmpTextLayer, 4> Layers;
};

struct TextMeshProvider;
struct CmpEntries { void *pCache; };
extern void FUN_142468900(void *arr, unsigned __int64 start, unsigned __int64 end, CmpEntries less);

struct TextMeshProvider {
    void *vtbl;
    void *prev;
    void *next;
    void *pCache;
    unsigned Flags;
    char pad0[0x2c - 0x24 + 0x0];
    char pad1[0x48 - 0x30];
    struct EntryArray {
        TextMeshEntry *Data; unsigned __int64 Size; unsigned __int64 Pol; void *pHeap;
        void Resize(unsigned __int64 n) {
            unsigned __int64 old = Size;
            FUN_14246d190(this, pHeap, n);
            if (n > old) {
                TextMeshEntry *p = Data + old;
                for (unsigned __int64 c = n - old; c; --c, ++p)
                    new (p) TextMeshEntry;
            }
        }
    } Entries;
    struct LayerArray {
        TextMeshLayer *Data; unsigned __int64 Size; unsigned __int64 Pol; void *pHeap;
        void Resize(unsigned __int64 n) {
            unsigned __int64 old = Size;
            FUN_14246d250(this, pHeap, n);
            if (n > old) {
                TextMeshLayer *p = Data + old;
                for (unsigned __int64 c = n - old; c; --c, ++p)
                    new (p) TextMeshLayer;
            }
        }
    } Layers;

    void addLayer(TmpTextStorage &storage, unsigned __int64 start, unsigned __int64 end) {
        FUN_14246e3a0(this, &storage, start, end);
    }
    void sortEntries(TmpTextStorage &storage);
};

// src: PC_PDB_2019 0x142472350
void TextMeshProvider::sortEntries(TmpTextStorage &storage)
{
    ArrayPaged<TmpTextMeshEntry, 6> &ea = storage.Entries;
    storage.Layers.Size = 0;
    CmpEntries cmp = { pCache };
    FUN_142468900(&ea, 0, ea.Size, cmp);

    unsigned __int64 start = 0;
    unsigned __int64 i;
    for (i = 0; i < storage.Entries.Size; ++i) {
        if (storage.Entries[start].Type != storage.Entries[i].Type || storage.Entries[start].pFill != storage.Entries[i].pFill) {
            if (i > start) {
                addLayer(storage, start, i);
                start = i;
            }
        }
    }
    if (i > start)
        addLayer(storage, start, i);

    Entries.Resize(storage.Entries.Size);
    Layers.Resize(storage.Layers.Size);

    for (unsigned __int64 j = 0; j < storage.Entries.Size; ++j) {
        const TmpTextMeshEntry &s = storage.Entries[j];
        TextMeshEntry &d = Entries.Data[j];
        d.Type = s.Type;
        d.Flags = s.Flags;
        d.Data = s.Data;
        SetP(d.pFill, (NTSObj *)s.pFill);
        d.x = s.a;
        d.y = s.b;
        d.z = s.c;
    }
    for (unsigned __int64 j = 0; j < storage.Layers.Size; ++j) {
        const TmpTextLayer &s = storage.Layers[j];
        TextMeshLayer &d = Layers.Data[j];
        d.a = s.a;
        d.b = s.b;
        d.c = s.c;
        SetV(d.pTex, 0);
        d.M.assign(HMatrix());
        NTSObj *p = s.pObj;
        if (p) ++p->RefCount;
        if (d.pObj) FUN_14210ecb0(d.pObj);
        d.pObj = p;
        d.Alpha = 1.0f;
    }
}

}
}
}   // namespace f4m_142472350
