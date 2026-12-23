// src/f4staging/f4blk_142250000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142251010
namespace f4m_142251010 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422218e0(void);

void FUN_142251010(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422218e0();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x70));
  }
  return;
}
}   // namespace f4m_142251010

// @f4 0x142251060
namespace f4m_142251060 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422218e0(void);

void FUN_142251060(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422218e0();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  return;
}
}   // namespace f4m_142251060

// @f4 0x1422510a0
namespace f4m_1422510a0 {
// src: PC_PDB_2019 0x1422510a0

namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase;
        class DisplayObjContainer;

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            template <int Stat>
            class RefCountCollector
            {
            public:
                char          m_pad00[0x94];    // +0x00
                unsigned char Flags;            // +0x94
            };

            enum
            {
                CollectorFlag_SkipChildren = 4
            };

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                static void ReleaseCall(RefCountCollector<Stat>* prcc,
                    const RefCountBaseGC<Stat>** ppobj);
            };

            typedef void (*ForEachChildFn)(RefCountCollector<328>*,
                const RefCountBaseGC<328>**);

            namespace Instances
            {
                namespace fl_events
                {
                    class EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        char m_padEvent[0x50];  // +0x08
                    };

                    typedef ForEachChildFn ForEachChildFnAlias;
                }
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObjectContainer : public fl_events::EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild58;      // +0x58
                        GFx::DisplayObjContainer*  m_pContainer60;  // +0x60
                        char                       m_pad68[0x08];   // +0x68
                        const RefCountBaseGC<328>* m_pChild70;      // +0x70
                    };
                }
            }
        }

        // The player side object an AS3 display object stands for.
        class DisplayObjectBase
        {
        public:
            // The slot in which this object is registered while it takes part
            // in collection.
            const AS3::RefCountBaseGC<328>** GetGCRef() const
            {
                return (const AS3::RefCountBaseGC<328>**)
                    ((const unsigned int*)this + 2 + (unsigned int)m_gcRefIndex);
            }

            char          m_pad00[0x6b];    // +0x00
            unsigned char m_bCollectable;   // +0x6b
            char          m_pad6c;          // +0x6c
            unsigned char m_gcRefIndex;     // +0x6d
        };

        // The container that holds the child display objects.
        class DisplayObjContainer
        {
        public:
            DisplayObjectBase* GetChildAt(unsigned int index) const;

            unsigned int GetNumChildren() const
            {
                return m_numChildren;
            }

            char         m_pad00[0xe0];     // +0x00
            unsigned int m_numChildren;     // +0xe0
        };
    }
}

extern "C" const char DAT_14208fb40[];

// Hands the object references this container owns to the collector, after the
// references of the base class, and then walks the child display objects.
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    Scaleform::GFx::AS3::ForEachChildFn pfnForEach) const
{
    typedef Scaleform::GFx::AS3::ForEachChildFn ForEachChildFn;

    fl_events::EventDispatcher::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild58)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild58);

    if (m_pChild70)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild70);

    Scaleform::GFx::DisplayObjContainer* pcontainer = m_pContainer60;
    if (!pcontainer)
        return;

    unsigned int count = pcontainer->GetNumChildren();
    for (unsigned int i = 0; i < count; ++i)
    {
        Scaleform::GFx::DisplayObjectBase* pchild = pcontainer->GetChildAt(i);

        // Only the children that take part in collection carry a slot.
        Scaleform::GFx::DisplayObjectBase* ptarget =
            (pchild->m_bCollectable & 1) ? pchild : 0;
        if (!ptarget)
            continue;

        const Scaleform::GFx::AS3::RefCountBaseGC<328>** pslot = ptarget->GetGCRef();
        if (!pslot)
            continue;

        if ((prcc->Flags & Scaleform::GFx::AS3::CollectorFlag_SkipChildren) != 0 ||
            (pfnForEach != (ForEachChildFn)(const void*)DAT_14208fb40 &&
             pfnForEach != Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseCall))
        {
            if (*pslot)
                pfnForEach(prcc, pslot);
        }
    }
}
}   // namespace f4m_1422510a0

// @f4 0x142251180
namespace f4m_142251180 {
// src: PC_PDB_2019 0x142251180
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kNamespace = 10 };
    unsigned int Flags;
    char pad04[4];
    void* Bonus;
    char value[0x18];
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kNamespace && !IsWeakRef(); }
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

namespace Instances { namespace fl_display {

class MovieClip
{
public:
    class FrameScript
    {
    public:
        void* pData;
        unsigned short Count;      // +0x08
        unsigned short BitCount;   // +0x0a

        const Value* GetValues() const { return (const Value*)((char*)pData + ((BitCount + 31) / 32) * 4); }
        void ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;
    };
};

void MovieClip::FrameScript::ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    if (pData)
    {
        const Value* values = GetValues();
        for (unsigned int i = 0; i < Count; ++i)
        {
            const Value& v = values[i];
            if (v.IsGarbageCollectable())
                ForEachChild_GC_Internal(prcc, v, op);
        }
    }
}

} }
} } }
}   // namespace f4m_142251180

// @f4 0x142251220
namespace f4m_142251220 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422218e0(void);

void FUN_142251220(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422218e0();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x70));
  }
  return;
}
}   // namespace f4m_142251220

// @f4 0x142251270
namespace f4m_142251270 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422510a0(void);

void FUN_142251270(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422510a0();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  return;
}
}   // namespace f4m_142251270

// @f4 0x1422512b0
namespace f4m_1422512b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422218e0(void);

void FUN_1422512b0(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422218e0();
  if (*(int64_t *)(argument1 + 0x60) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x60));
  }
  if (*(int64_t *)(argument1 + 0x68) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x68));
  }
  return;
}
}   // namespace f4m_1422512b0

// @f4 0x142251300
namespace f4m_142251300 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422510a0(void);
extern void FUN_142251180(uint64_t, uint64_t, uint64_t);

void FUN_142251300(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422510a0();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  FUN_142251180((uint64_t)(argument1 + 0x80), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_142251300

// @f4 0x142251350
namespace f4m_142251350 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422218e0(void);

void FUN_142251350(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422218e0();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x70));
  }
  return;
}
}   // namespace f4m_142251350

// @f4 0x1422513a0
namespace f4m_1422513a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1422510a0(void);

void FUN_1422513a0(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_1422510a0();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  return;
}
}   // namespace f4m_1422513a0

// @f4 0x1422513e0
namespace f4m_1422513e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void FUN_1420c6890(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VectorU32 {
    char pad[0x18];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x1422513e0
void FUN_1422513e0(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe2) | 2;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_1422513e0

// @f4 0x142251450
namespace f4m_142251450 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void FUN_1420c6890(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VectorU32 {
    char pad[0x18];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x142251450
void FUN_142251450(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe3) | 3;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_142251450

// @f4 0x1422514c0
namespace f4m_1422514c0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    union VU
    {
        double NValue;
        void* VObj[2];
    };

    enum KindType { kNumber = 4, kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    void SetNumber(double n)
    {
        if (IsRefCounted())
            Release();
        Flags &= ~0x1b;
        Flags |= kNumber;
        VU v;
        v.NValue = n;
        value = v;
    }

    uint32_t Flags;
    char pad[4];
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

class ArrayBase { public: virtual void v0(); char pad[0x10]; };

template <class T>
class VectorBase : public ArrayBase
{
public:
    void Get(unsigned long ind, Value& v) const;

    T* Data;            // 0x18
    uint32_t Size;      // 0x20
};

// src: PC_PDB_2019 0x1422514c0
template <>
void VectorBase<double>::Get(unsigned long ind, Value& v) const
{
    if (ind < Size)
        v.SetNumber(Data[ind]);
}

} } }
}   // namespace f4m_1422514c0

// @f4 0x142251530
namespace f4m_142251530 {
// src: PC_PDB_2019 0x142251530 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (LowerBoundSized)
        // the first position in a sorted run whose element is not less than the key
        template <class Items, class Key>
        unsigned __int64 LowerBoundSized(const Items& items, unsigned __int64 count, const Key& key)
        {
            __int64 first = 0;
            __int64 remaining = count;
            while (remaining > 0)
            {
                __int64 half = remaining >> 1;
                __int64 middle = first + half;
                if (items[middle] < key)
                {
                    first = middle + 1;
                    remaining = remaining - half - 1;
                }
                else
                {
                    remaining = half;
                }
            }
            return first;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (members, unions, copy constructor, destructor, kind helpers, reference helpers, GetUndefined)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                // the value slot is two 8-byte halves
                struct VStruct
                {
                    uint64_t unknown000;
                    uint64_t unknown008;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        other.AddRef();
                    }
                }
                ~Value() { Release(); }

                static const Value& GetUndefined();

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        AddRefWeakRef();
                    }
                    else
                    {
                        AddRefInternal();
                    }
                }

                void AddRefWeakRef() const;
                void AddRefInternal() const;
                void ReleaseWeakRef();
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (nested FrameScript with members, GetDescs, Get; Descr with members, constructor, operator<)
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            struct Descr
                            {
                                Descr(unsigned int frame, const Value& method) : Method(method), Frame(frame) {}

                                bool operator<(const Descr& other) const { return Frame < other.Frame; }

                                Value Method;
                                unsigned int Frame;
                            };

                            // the descriptors follow the frame bit set, which is padded to whole 32-bit words
                            Descr* GetDescs() const { return reinterpret_cast<Descr*>(pData + (FrameCnt + 31) / 32 * 4); }

                            const Descr* Get(unsigned int frameNum);

                            unsigned char* pData;
                            unsigned short DescrCnt;
                            unsigned short FrameCnt;
                        };
                    };

                    const MovieClip::FrameScript::Descr* MovieClip::FrameScript::Get(unsigned int frameNum)
                    {
                        // one bit per frame says whether the frame has a script; the scripts are sorted by frame
                        if (frameNum < FrameCnt && (pData[frameNum >> 3] & (1 << (frameNum & 7))))
                        {
                            const Descr* descs = GetDescs();
                            unsigned __int64 index = Alg::LowerBoundSized(descs, DescrCnt, Descr(frameNum, Value::GetUndefined()));
                            if (descs[index].Frame == frameNum)
                            {
                                return &descs[index];
                            }
                        }
                        return 0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142251530

// @f4 0x142251670
namespace f4m_142251670 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kInt = 2,
        kUInt = 3,
        kNamespace = 10
    };

    struct VU { double VNumber; double VPad; };
    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) ReleaseWeakRef();
            else ReleaseInternal();
        }
    }
    void SetNumber(double v) {
        Release();
        Flags = (Flags & ~0x1Fu) | kNumber;
        VU u; u.VNumber = v; value = u;
    }
};

struct DoubleVector {
    char pad00[0x58];
    double* Data;
    unsigned int Size;
};

void FUN_142251670(DoubleVector* apThis, unsigned int aiIndex, Value& arResult) {
    if (aiIndex < apThis->Size) {
        arResult.SetNumber(apThis->Data[aiIndex]);
    }
}

}
}
}
}   // namespace f4m_142251670

// @f4 0x1422516e0
namespace f4m_1422516e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void FUN_1420c6890(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VectorU32 {
    char pad[0x58];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x1422516e0
void FUN_1422516e0(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe2) | 2;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_1422516e0

// @f4 0x142251750
namespace f4m_142251750 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void FUN_1420c6890(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VectorU32 {
    char pad[0x58];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x142251750
void FUN_142251750(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe3) | 3;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_142251750

// @f4 0x142251800
namespace f4m_142251800 {
// src: blend mode name strings
int GetBlendMode(const char*** self)
{
    const char* name = **self;
    int mode = 0;
    if (strcmp(name, "normal") == 0)
        mode = 1;
    else if (strcmp(name, "add") == 0)
        mode = 8;
    else if (strcmp(name, "alpha") == 0)
        mode = 11;
    else if (strcmp(name, "multiply") == 0)
        mode = 3;
    else if (strcmp(name, "subtract") == 0)
        mode = 9;
    else if (strcmp(name, "layer") == 0)
        mode = 2;
    else if (strcmp(name, "screen") == 0)
        mode = 4;
    else if (strcmp(name, "lighten") == 0)
        mode = 5;
    else if (strcmp(name, "darken") == 0)
        mode = 6;
    else if (strcmp(name, "difference") == 0)
        mode = 7;
    else if (strcmp(name, "invert") == 0)
        mode = 10;
    else if (strcmp(name, "erase") == 0)
        mode = 12;
    else if (strcmp(name, "overlay") == 0)
        mode = 13;
    else if (strcmp(name, "hardlight") == 0)
        mode = 14;
    return mode;
}
}   // namespace f4m_142251800

// @f4 0x142251b70
namespace f4m_142251b70 {
// Stand-in for the class that owns FUN_142251b70; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk142325120 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* FUN_142251b70();
};

// Returns the pointer stored at offset 0x78.
void* Unk142325120::FUN_142251b70()
{
    return unk78;
}
}   // namespace f4m_142251b70

// @f4 0x142251b80
namespace f4m_142251b80 {
namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class Stage
{
public:
    const ASString& GetCurrentStageOrientation() const;

    char DisplayObjContainerBase[272];
    void* pRoot;
    void* FrameCounterObj;
    ASString CurrentStageOrientation;
    unsigned int MouseCursorEventCnt;
};

// src: PC_PDB_2019 0x142251b80
// Returns the orientation string kept in the stage.
const ASString& Stage::GetCurrentStageOrientation() const
{
    return CurrentStageOrientation;
}

} } }
}   // namespace f4m_142251b80

// @f4 0x142251b90
namespace f4m_142251b90 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142251b90();
};

int BGSActionData::FUN_142251b90() {
    return 0;
}
}   // namespace f4m_142251b90

// @f4 0x142251ba0
namespace f4m_142251ba0 {
struct Header_142251ba0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint16_t count;   
};

int64_t FUN_142251ba0(Header_142251ba0* header, uint32_t index)
{
    int words = (header->count + 31) / 32;
    return (int64_t)(words * 4) + (int64_t)index * 40;
}
}   // namespace f4m_142251ba0

// @f4 0x142251bd0
namespace f4m_142251bd0 {
// src: PC_PDB_2019 0x142251bd0
void* FUN_142251bd0(void* self) {
    unsigned short raw = *(unsigned short*)((char*)self + 0xa);
    int slots = (raw + 31) / 32;
    void* base = *(void**)self;
    return (char*)base + slots * 4;
}
}   // namespace f4m_142251bd0

// @f4 0x142251bf0
namespace f4m_142251bf0 {
namespace Scaleform
{
namespace GFx
{
// The orientation values the player reports to ActionScript.
namespace OrientationEvent
{
enum OrientationType : int;
}

class MovieImpl
{
public:
    OrientationEvent::OrientationType GetDeviceOrientation() const;
};
}
}

// src: PC_PDB_2019 0x142251bf0
Scaleform::GFx::OrientationEvent::OrientationType Scaleform::GFx::MovieImpl::GetDeviceOrientation() const
{
    // The orientation word sits at 0x3120 of the movie object; its layout is
    // not part of this unit.
    return *(const OrientationEvent::OrientationType*)((const char*)this + 0x3120);
}
}   // namespace f4m_142251bf0

// @f4 0x142251c00
namespace f4m_142251c00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


void* FUN_142251c00(Object* apArg1)
{
    return apArg1->m28->m80->m208;
}
}   // namespace f4m_142251c00

// @f4 0x142251c20
namespace f4m_142251c20 {
// FUN_142251c20: returns the 64-bit value stored at offset 0x40 of the object.
uint64_t FUN_142251c20(const void* self) {
    return *reinterpret_cast<const uint64_t*>(static_cast<const char*>(self) + 0x40);
}
}   // namespace f4m_142251c20

// @f4 0x142251c30
namespace f4m_142251c30 {
struct Record_142251c30
{
    unsigned __int64 unk00;
    unsigned char value;
};
unsigned char FUN_142251c30(const Record_142251c30* record)
{
    return record->value;
}
}   // namespace f4m_142251c30

// @f4 0x142251c40
namespace f4m_142251c40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x110];
    Object2* m110; // +0x110
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void FUN_142251c40(Object* apArg1)
{
    apArg1->m110->vf10();
}
}   // namespace f4m_142251c40

// @f4 0x142251c50
namespace f4m_142251c50 {
struct Node_142251c50
{
    uint32_t flags;          
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;             
};

void* FUN_142251530(void* base);
void FUN_142080fd0(void* target, Node_142251c50* node);

bool FUN_142251c50(void* base, void* unused, void* target)
{
    Node_142251c50* node = static_cast<Node_142251c50*>(FUN_142251530(static_cast<char*>(base) + 0x80));
    if (node != 0)
    {
        int kind = node->flags & 0x1f;
        if (kind < 0xc)
        {
            if ((uint32_t)(kind - 5) > 2)
                return false;
        }
        if ((uint32_t)(kind - 0xc) <= 3 || kind == 0xa)
        {
            if (node->unk10 == 0)
                return false;
        }
        FUN_142080fd0(target, node);
        return true;
    }
    return false;
}
}   // namespace f4m_142251c50

// @f4 0x142251cb0
namespace f4m_142251cb0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142251cb0()
{
    return false;
}
}   // namespace f4m_142251cb0

// @f4 0x142251cc0
namespace f4m_142251cc0 {
// A Rectangle's data: an fl::Object base subobject followed by four doubles.
struct RectangleData {
    char base[0x40];
    double height;
    double width;
    double x;
    double y;
};

// Returns the rectangle's height.
double FUN_142251cc0(const RectangleData* self) {
    return self->height;
}
}   // namespace f4m_142251cc0

// @f4 0x142251cd0
namespace f4m_142251cd0 {
struct Object_142251cd0
{
    uint8_t unk00[0x70];   
    void* unk70;           
};

uint32_t FUN_142251ce0(void* ptr);

uint32_t FUN_142251cd0(Object_142251cd0* obj)
{
    void* ptr = obj->unk70;
    if (ptr != 0)
        return FUN_142251ce0(ptr);
    return 0;
}
}   // namespace f4m_142251cd0

// @f4 0x142251f30
namespace f4m_142251f30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x48];
    int m48; // +0x48
};


int FUN_142251f30(Object* apArg1)
{
    return apArg1->m8->m48;
}
}   // namespace f4m_142251f30

// @f4 0x142251f40
namespace f4m_142251f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1422cfb80(void*, void*);

int FUN_142251f40(Object* apArg1)
{
    int tmp;
    FUN_1422cfb80(apArg1->m10, &tmp);
    return tmp;
}
}   // namespace f4m_142251f40
