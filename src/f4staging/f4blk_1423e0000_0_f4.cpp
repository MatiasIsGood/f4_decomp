// src/f4staging/f4blk_1423e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423e0550
namespace f4m_1423e0550 {
// src: PC_PDB_2019 0x1423e0550 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base)
        class RefCountImpl
        {
        public:
            virtual ~RefCountImpl();

            uint8_t unknown008[0x8];
        };

        class Filter : public RefCountImpl
        {
            uint8_t unknown010[0x8];
        };

        // src: PDB 1.10.155 (base, member, operator[])
        class ColorMatrixFilter : public Filter
        {
        public:
            // an index past the matrix reads as zero
            float operator[](unsigned int i) const { return i < 20 ? MatrixData[i] : 0.0f; }

            float MatrixData[20];
        };
    }

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                // a new strong reference: one more count, and the collector's state and finalize bits are cleared
                void AddRef() const { RefCount = (RefCount + 1) & ~0x70400000ul; }

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor from Pickable, destructor, operator=, operator*, operator->, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(Pickable<T> v) : pObject(v.GetPtr()) {}
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                        {
                            other.pObject->AddRef();
                        }
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                T& operator*() const { return *pObject; }
                T* operator->() const { return pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor, destructor, kind helpers, SetNumber, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType kind) { Flags = (Flags & ~0x1ful) | kind; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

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
                void ReleaseWeakRef();
            };

            namespace Instances
            {
                namespace fl
                {
                    class Array;
                }
            }

            // src: PDB 1.10.155 (MakeArray)
            class VM
            {
            public:
                Pickable<Instances::fl::Array> MakeArray() const;
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (Resize, Set)
                class SparseArray
                {
                public:
                    void Resize(unsigned __int64 count);
                    void Set(unsigned __int64 pos, const Value& item);

                    uint8_t unknown000[0x68];
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, Resize, Set)
                    class Array : public Object
                    {
                    public:
                        void Resize(unsigned __int64 count) { SA.Resize(count); }
                        void Set(unsigned __int64 pos, const Value& item) { SA.Set(pos, item); }

                        Impl::SparseArray SA;
                    };
                }

                namespace fl_filters
                {
                    // src: PDB 1.10.155 (base, member, GetFilterData)
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Render::Filter* GetFilterData() const { return FilterData.GetPtr(); }

                        Ptr<Render::Filter> FilterData;
                    };

                    // src: PDB 1.10.155 (base, GetColorMatrixFilterData, matrixGet)
                    class ColorMatrixFilter : public BitmapFilter
                    {
                    public:
                        Render::ColorMatrixFilter* GetColorMatrixFilterData() const
                        {
                            return static_cast<Render::ColorMatrixFilter*>(GetFilterData());
                        }

                        void matrixGet(SPtr<fl::Array>& result);
                    };

                    void ColorMatrixFilter::matrixGet(SPtr<fl::Array>& result)
                    {
                        SPtr<fl::Array> asArray = GetVM().MakeArray();
                        asArray->Resize(20);
                        const Render::ColorMatrixFilter* data = GetColorMatrixFilterData();
                        // entries 5, 10 and 15 come from the values stored after the 4x4 block (16 + i / 5), the rest from the block
                        for (unsigned int i = 0; i < 20; i++)
                        {
                            Value v;
                            if (i % 5 == 0 && i != 0)
                            {
                                v.SetNumber((double)(*data)[16 + i / 5]);
                            }
                            else
                            {
                                v.SetNumber((double)(*data)[i / 5 * 4 + i % 5]);
                            }
                            asArray->Set(i, v);
                        }
                        result = asArray;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423e0550
