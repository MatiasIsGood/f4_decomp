// src/f4staging/f4blk_142240000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224cc60
namespace f4m_14224cc60 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
namespace Instances { namespace fl_display {
class DisplayObject {
public:
    virtual ~DisplayObject();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};
}}
namespace Instances { namespace fl_display {
class BitmapData : public Object {};
class __declspec(novtable) Bitmap : public DisplayObject {
public:
    void* FUN_14224cc60(unsigned int flags);   // scalar deleting destructor (unnamed)
    SPtr<BitmapData> pBitmapData;   // 70
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// unnamed scalar deleting destructor of Instances::fl_display::Bitmap
void* Instances::fl_display::Bitmap::FUN_14224cc60(unsigned int flags) {
    this->Bitmap::~Bitmap();
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_14224cc60
