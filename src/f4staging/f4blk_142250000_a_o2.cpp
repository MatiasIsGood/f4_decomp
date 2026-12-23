// src/f4staging/f4blk_142250000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225af10
namespace f4m_14225af10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225af30(void*, Object*);

void* FUN_14225af10(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225af30(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225af10

// @f4 0x14225af30
namespace f4m_14225af30 {
namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    Point(T px, T py) : x(px), y(py) {}

    T x;
    T y;
};

}  // namespace Render

namespace GFx {

class InteractiveObject;

class MovieImpl {
public:
    InteractiveObject* GetTopMostEntity(const Render::Point<float>& pt, unsigned int flags, bool includeHidden,
                                        const InteractiveObject* exclude);
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p);
};

template <int N>
class RefCountBaseGC {
public:
    void Release() const {
        unsigned int& refCount = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(const_cast<RefCountBaseGC*>(this)) + 0x20);
        if (refCount & 0x3fffff) {
            refCount--;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject;

class DisplayObjectContainer {};

class Sprite : public DisplayObjectContainer {
public:
    void dropTargetGet(SPtr<DisplayObject>& result);
};

}  // namespace fl_display
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14225af30
void Scaleform::GFx::AS3::Instances::fl_display::Sprite::dropTargetGet(SPtr<DisplayObject>& result)
{
    char* const self = reinterpret_cast<char*>(this);
    char* const renderObj = *reinterpret_cast<char**>(self + 0x60);
    char* const renderRoot = *reinterpret_cast<char**>(renderObj + 0x20);
    Scaleform::GFx::MovieImpl* const movie = *reinterpret_cast<Scaleform::GFx::MovieImpl**>(renderRoot + 0x10);

    Scaleform::Render::Point<float> mousePos(*reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x2208),
                                             *reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x220c));

    Scaleform::GFx::InteractiveObject* const top = movie->GetTopMostEntity(
        mousePos, 0, true, reinterpret_cast<const Scaleform::GFx::InteractiveObject*>(renderObj));
    if (top) {
        char* const topBytes = reinterpret_cast<char*>(top);
        char* sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        void** vtbl = *reinterpret_cast<void***>(sub);
        void* base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* first = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        void** firstVtbl = *reinterpret_cast<void***>(first);
        reinterpret_cast<void (*)(void*, bool)>(firstVtbl[14])(first, true);

        sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        vtbl = *reinterpret_cast<void***>(sub);
        base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* second = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        char* const secondBytes = reinterpret_cast<char*>(second);
        uintptr_t target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x10);
        if (target == 0) {
            target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x8);
        }
        if (target & 1) {
            target -= 1;
        }
        result.SetPtr(reinterpret_cast<DisplayObject*>(target));
    } else {
        DisplayObject* cur = result.pObject;
        if (cur != nullptr) {
            if (reinterpret_cast<uintptr_t>(cur) & 1) {
                result.pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(cur) - 1);
            } else {
                reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(cur)->Release();
            }
            result.pObject = nullptr;
        }
    }
}
}   // namespace f4m_14225af30
