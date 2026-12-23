// src/f4staging/f4blk_142250000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142255290
namespace f4m_142255290 {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void *heapOperations[10];
        void *(*Alloc)(MemoryHeap *, size_t, void *);
        void *(*Realloc)(MemoryHeap *, void *, size_t);
    };
    const VTable *operations;

  public:
    void *Alloc(size_t size) { return operations->Alloc(this, size, 0); }
    void *Realloc(void *p, size_t size) { return operations->Realloc(this, p, size); }
};
extern MemoryHeap *DAT_146577eb0;

namespace Alg {
template <class Array, class Less> void QuickSortSliced(Array &, size_t, size_t, Less);
}
namespace GFx {
namespace AS3 {
class Value {
    unsigned Flags;
    void *Bonus, *V1, *V2;
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

  public:
    enum Kind { RefCounted = 10 };
    Kind kind() const { return static_cast<Kind>(Flags & 31); }
    static const Value &GetUndefined();
    void Assign(const Value &);
    Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), V1(v.V1), V2(v.V2) {
        if (v.kind() > 9) {
            if (static_cast<unsigned char>(v.Flags >> 9) & 1)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
    ~Value() {
        if (kind() > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
};

namespace Instances {
namespace fl_display {
class MovieClip {
  public:
    class FrameScript {
      public:
        struct Descr {
            Value Script;
            unsigned Frame;
            Descr(unsigned frame) : Script(Value::GetUndefined()), Frame(frame) {}
            Descr(const Descr &);
            void operator=(const Descr &other) {
                Script.Assign(other.Script);
                Frame = other.Frame;
            }
        };
        unsigned char *pData;
        unsigned short Count, TotalFrames;
        int bitmapSize() const { return ((TotalFrames + 31) / 32) * 4; }
        Descr *scripts() const { return reinterpret_cast<Descr *>(pData + bitmapSize()); }
        bool contains(unsigned frame) const { return (pData[size_t(frame) >> 3] & (1 << (frame & 7))) != 0; }
        void mark(unsigned frame) { pData[size_t(frame) >> 3] |= 1 << (frame & 7); }
        ptrdiff_t lowerBound(const Descr *table, const Descr &key) const {
            ptrdiff_t first = 0;
            for (ptrdiff_t remaining = Count; remaining > 0;) {
                ptrdiff_t half = remaining >> 1;
                ptrdiff_t middle = first + half;
                if (table[middle].Frame < key.Frame) {
                    first = middle + 1;
                    remaining -= half + 1;
                } else
                    remaining = half;
            }
            return first;
        }
        void resize(unsigned capacity) {
            const size_t size = bitmapSize() + capacity * sizeof(Descr);
            pData = static_cast<unsigned char *>(DAT_146577eb0->Realloc(pData, size));
        }
        void sortScripts(Descr *sorted, unsigned valid);
        void Set(MemoryHeap *, unsigned, unsigned, const Descr *);
    };
};
typedef MovieClip::FrameScript::Descr Descr;
extern bool FUN_14224f600(const Descr &, const Descr &);

inline void MovieClip::FrameScript::sortScripts(Descr *sorted, unsigned valid) {
    if (Count != valid) {
        Count = static_cast<unsigned short>(valid);
        resize(Count);
    }
    Alg::QuickSortSliced(sorted, 0, Count, FUN_14224f600);
}
// src: PC_PDB_2019 0x142255290
void MovieClip::FrameScript::Set(MemoryHeap *pheap, unsigned totalFrames, unsigned cnt,
                                 const Descr *pdescriptors) {
    Descr *table;
    unsigned valid = 0;
    if (pData) {
        valid = Count;
        unsigned added = 0;
        for (ptrdiff_t i = int(cnt) - 1; i >= 0; --i) {
            unsigned frame = pdescriptors[i].Frame;
            if (frame >= TotalFrames)
                continue;
            if (!contains(frame)) {
                ++added;
                continue;
            }
            Descr *table = scripts();
            ptrdiff_t first = lowerBound(table, Descr(frame));
            table[first] = pdescriptors[i];
        }
        unsigned capacity = Count + added;
        if (added) {
            resize(capacity);
            table = scripts();
            int pos = int(capacity) - 1;
            for (int i = int(cnt) - 1; pos >= Count && i >= 0; --i) {
                unsigned frame = pdescriptors[i].Frame;
                if (frame < TotalFrames && !contains(frame)) {
                    new (table + pos--) Descr(pdescriptors[i]);
                    mark(frame);
                    ++valid;
                }
            }
            if (capacity != valid)
                memcpy(table + Count, table + valid, (capacity - valid) * sizeof(Descr));
            Count = static_cast<unsigned short>(capacity);
        }
    } else if (cnt) {
        Count = (unsigned short)(cnt < totalFrames ? cnt : totalFrames);
        TotalFrames = (unsigned short)totalFrames;
        pData = static_cast<unsigned char *>(pheap->Alloc(bitmapSize() + Count * sizeof(Descr)));
        if (!pData)
            return;
        memset(pData, 0, (TotalFrames + 7) / 8);
        Descr *initial = scripts();
        int i = Count - 1;
        int pos = i;
        for (; i >= 0; --i) {
            unsigned frame = pdescriptors[i].Frame;
            if (frame < TotalFrames && !contains(frame)) {
                new (initial + pos--) Descr(pdescriptors[i]);
                mark(frame);
                ++valid;
            }
        }
        if (Count != valid)
            memcpy(initial, initial + (Count - valid), valid * sizeof(Descr));
    }
    sortScripts(scripts(), valid);
}
}
}
}
}
}
}   // namespace f4m_142255290
