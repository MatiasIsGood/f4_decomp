// src/f4staging/f4blk_142230000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223fa60
namespace f4m_14223fa60 {
// src: PC_PDB_2019 0x14223fa60 (function name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator, parameter and local names, layouts, template
// arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringNode;

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds and masks, the copy constructor, destructor, assignment,
            // AddRef / Release and the helpers they call): an ActionScript value; kinds above kClassTraits hold a
            // counted reference, strong or weak
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }
                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void AddRef() const
                {
                    if (IsRefCounted())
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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class)
                    class MovieClip
                    {
                    public:
                        // src: PDB 1.10.155 (class)
                        class FrameScript
                        {
                        public:
                            // src: PDB 1.10.155 (struct, members, copy constructor and its parameter): a frame
                            // number and the method to run on it
                            struct Descr
                            {
                                Descr(const Descr& other) : Method(other.Method), Frame(other.Frame) {}

                                Value Method;
                                unsigned Frame;
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (function name and parameters); forced inline, as the library declares it
        template <class Element>
        __forceinline void Swap(Element& a, Element& b)
        {
            Element held(a);
            a = b;
            b = held;
        }

        template <class Sequence, class Ordering>
        void QuickSortSliced(Sequence& arr, unsigned __int64 start, unsigned __int64 end, Ordering less);

        typedef GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameDescr;

        // Sorts the elements start .. end - 1 of arr (end is exclusive) by quicksort without recursion: the larger
        // part of each split is kept on stack while the smaller is sorted, and parts of up to nine elements are
        // finished by insertion.
        template <>
        void QuickSortSliced<FrameDescr*, bool (*)(const FrameDescr&, const FrameDescr&)>(
            FrameDescr*& arr, unsigned __int64 start, unsigned __int64 end,
            bool (*less)(const FrameDescr&, const FrameDescr&))
        {
            enum
            {
                InsertionLimit = 9
            };

            if (end - start < 2)
            {
                return;
            }

            __int64 stack[80];
            __int64* pending = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 span = high - low;
                __int64 left;
                __int64 right;
                __int64 centre;

                if (span > InsertionLimit)
                {
                    // the middle element is the pivot, kept at low while the part is split
                    centre = low + span / 2;
                    Swap(arr[low], arr[centre]);

                    left = low + 1;
                    right = high - 1;

                    // order the first, the pivot and the last
                    if (less(arr[right], arr[left]))
                    {
                        Swap(arr[right], arr[left]);
                    }
                    if (less(arr[low], arr[left]))
                    {
                        Swap(arr[low], arr[left]);
                    }
                    if (less(arr[right], arr[low]))
                    {
                        Swap(arr[right], arr[low]);
                    }

                    for (;;)
                    {
                        do
                        {
                            left++;
                        } while (less(arr[left], arr[low]));
                        do
                        {
                            right--;
                        } while (less(arr[low], arr[right]));

                        if (left > right)
                        {
                            break;
                        }

                        Swap(arr[left], arr[right]);
                    }

                    Swap(arr[low], arr[right]);

                    // keep the larger part for later
                    if (right - low > high - left)
                    {
                        pending[0] = low;
                        pending[1] = right;
                        low = left;
                    }
                    else
                    {
                        pending[0] = left;
                        pending[1] = high;
                        high = right;
                    }
                    pending += 2;
                }
                else
                {
                    right = low;
                    left = right + 1;

                    for (; left < high; right = left, left++)
                    {
                        for (; less(arr[right + 1], arr[right]); right--)
                        {
                            Swap(arr[right + 1], arr[right]);
                            if (right == low)
                            {
                                break;
                            }
                        }
                    }

                    if (pending > stack)
                    {
                        pending -= 2;
                        low = pending[0];
                        high = pending[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14223fa60
