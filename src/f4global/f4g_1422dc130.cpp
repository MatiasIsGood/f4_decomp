#include "f4_common.h"
#include <new>
#include <string.h>

extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee7b40[];
bool __fastcall FUN_1423f5a40(const void* cmd, void* img);
void* __fastcall FUN_1423f5ec0(void* queue, size_t size, void* queueField);
void __fastcall FUN_1423f4fe0(void* queue);

}

struct Size_1422dc130 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422dc130 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422dc130 GetSize() const = 0;
};

struct Rect_1422dc130 {
    int32_t v[4];
    __forceinline Rect_1422dc130() {}
    __forceinline Rect_1422dc130(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dc130(const Size_1422dc130& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dc130(const Rect_1422dc130& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422dc130 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422dc130(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422dc130(const Point_1422dc130& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422dc130 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422dc130 {
    uint8_t pad00[0x148];
    ContextNotify_1422dc130* notify;
};

struct DrawableImage_1422dc130 : public RefCounted_1422dc130 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422dc130* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!FUN_1423f5a40(&cmd, this)) {
            void* mem = FUN_1423f5ec0(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                FUN_1423f4fe0(pCmdQueue);
            }
        }
    }

    // Queues or executes a Threshold drawable image command with source rect, destination point, and threshold parameters.
    // src: PC_PDB_2019 0x1422dc130
    void Threshold(DrawableImage_1422dc130* src, const Rect_1422dc130& srcRect, const Point_1422dc130& dstPt, uint32_t op, uint32_t threshold, uint32_t color, uint32_t mask, bool copySource);
};

struct Ptr_1422dc130 {
    DrawableImage_1422dc130* p;
    __forceinline Ptr_1422dc130(DrawableImage_1422dc130* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422dc130(const Ptr_1422dc130& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422dc130() {
        if (p) p->Release();
    }
};

struct DICommand_1422dc130 {
    void** vtable;
    Ptr_1422dc130 pImage;
    __forceinline DICommand_1422dc130(DrawableImage_1422dc130* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422dc130(const DICommand_1422dc130& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422dc130() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422dc130 : public DICommand_1422dc130 {
    __forceinline DICommand_SourceRectBase_1422dc130(DrawableImage_1422dc130* img) : DICommand_1422dc130(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422dc130(const DICommand_SourceRectBase_1422dc130& o) : DICommand_1422dc130(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422dc130 : public DICommand_SourceRectBase_1422dc130 {
    Ptr_1422dc130 pSource;
    Rect_1422dc130 SourceRect;
    Point_1422dc130 DestPoint;
    __forceinline DICommand_SourceRect_1422dc130(DrawableImage_1422dc130* img, DrawableImage_1422dc130* src,
                                           const Rect_1422dc130& r, const Point_1422dc130& pt)
        : DICommand_SourceRectBase_1422dc130(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422dc130(const DICommand_SourceRect_1422dc130& o)
        : DICommand_SourceRectBase_1422dc130(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422dc130 : public DICommand_SourceRect_1422dc130 {
    __forceinline DICommand_DerivedBase_1422dc130(DrawableImage_1422dc130* img, DrawableImage_1422dc130* src,
                                            const Rect_1422dc130& r, const Point_1422dc130& pt)
        : DICommand_SourceRect_1422dc130(img, src, r, pt) {
        vtable = DAT_142ee7b40;
    }
    __forceinline DICommand_DerivedBase_1422dc130(const DICommand_DerivedBase_1422dc130& o)
        : DICommand_SourceRect_1422dc130(o) {
        vtable = DAT_142ee7b40;
    }
};

struct DICommand_Threshold_1422dc130 : public DICommand_DerivedBase_1422dc130 {
    uint32_t Op;
    uint32_t ThresholdVal;
    uint32_t Color;
    uint32_t Mask;
    bool CopySource;
    uint8_t pad41[7];

    __forceinline DICommand_Threshold_1422dc130(DrawableImage_1422dc130* img, DrawableImage_1422dc130* src,
                                          const Rect_1422dc130& r, const Point_1422dc130& pt,
                                          uint32_t op, uint32_t th, uint32_t col, uint32_t mask, bool copySrc)
        : DICommand_DerivedBase_1422dc130(img, src, r, pt),
          Op(op), ThresholdVal(th), Color(col), Mask(mask), CopySource(copySrc) {}
    __forceinline DICommand_Threshold_1422dc130(const DICommand_Threshold_1422dc130& o)
        : DICommand_DerivedBase_1422dc130(o),
          Op(o.Op), ThresholdVal(o.ThresholdVal), Color(o.Color), Mask(o.Mask), CopySource(o.CopySource) {}
};

void DrawableImage_1422dc130::Threshold(DrawableImage_1422dc130* src, const Rect_1422dc130& srcRect, const Point_1422dc130& dstPt,
                                  uint32_t op, uint32_t threshold, uint32_t color, uint32_t mask, bool copySource) {
    addCommand(DICommand_Threshold_1422dc130(this, src, srcRect, dstPt, op, threshold, color, mask, copySource));
}
