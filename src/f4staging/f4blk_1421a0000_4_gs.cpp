// src/f4staging/f4blk_1421a0000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421a40e0
namespace f4m_1421a40e0 {
namespace Scaleform { namespace GFx {

namespace NumberUtil {
double POSITIVE_INFINITY();

inline bool IsNaNOrInfinity(double value)
{
    union { double number; uint64_t bits; } representation;
    representation.number = value;
    const uint64_t exponent = 0x7ff0000000000000ULL;
    return (representation.bits & exponent) == exponent;
}
}

namespace AS3 {
template<int Stat> class RefCountCollector;

template<int Stat> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
private:
    // Reconstructed from the collector's list operations.
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    unsigned RefCount;
};

class Traits;

class Object : public RefCountBaseGC<328>
{
    class UserDataHolder;
    // Inferred from the instance constructor, property lookup and SetUserData.
    Traits* pTraits;
    void* pDynamicAttributeTable;
    UserDataHolder* pUserData;
};

class Instance : public Object {};
namespace Instances { namespace fl {
class Object : public Instance {};

class Date : public Object
{
public:
    enum TimeEntry { Hour, Minute, Second, Millisecond }; // Names inferred from MakeTime.
    void applyTimeArg(TimeEntry arg, double value, double tza);

    static double MakeTime(double hour, double minute, double second, double ms);

    static double TimeClip(double time)
    {
        if (NumberUtil::IsNaNOrInfinity(time) || fabs(time) > 8.64e15)
            return NumberUtil::POSITIVE_INFINITY();
        return time > 0.0 ? floor(time) : ceil(time);
    }

    class TimeHolder
    {
    public:
        TimeHolder(double value, double tza);

        // Member names inferred from the constructor and MakeDate.
        double parts[4]; // Indexed hour, minute, second and millisecond components.
        double day;
        double zoneAdjustment;
    };

private:
    int LocalTZA;
    bool UseDST;
    double TimeValue;
};

// src: PC_PDB_2019 0x1421a40e0
void Date::applyTimeArg(TimeEntry arg, double value, double tza)
{
    TimeHolder t(TimeValue, tza);
    t.parts[arg] = value;
    TimeValue = TimeClip(t.day * 86400000.0
                         + MakeTime(t.parts[Hour], t.parts[Minute], t.parts[Second], t.parts[Millisecond])
                         - t.zoneAdjustment);
}

} } } } }
}   // namespace f4m_1421a40e0

// @f4 0x1421a41d0
namespace f4m_1421a41d0 {
// src: PC_PDB_2019 0x1421a41d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, constructors, destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNumber, Convert2Number, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = v;
                }

                CheckResult Convert2Number(double& result) const;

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
                uint8_t unknown004[0xc];
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (layout)
            class Object
            {
            public:
                virtual ~Object();

                uint8_t unknown008[0x38];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, TimeEntry, TimeHolder with its members, constructor and MakeDate, applyTimeArgs)
                    class Date : public Object
                    {
                    public:
                        enum TimeEntry
                        {
                            Time_Hour = 0,
                            Time_Minute = 1,
                            Time_Second = 2,
                            Time_Ms = 3,
                            Time_Entry_Count = 4
                        };

                        struct TimeHolder
                        {
                            TimeHolder(double timeValue, double tza);
                            double MakeDate() const;

                            double Entries[4];
                            double Day;
                            double TZA;
                        };

                        void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry firstArg, double tza);

                        uint8_t unknown040[0x8];
                        double TimeValue;
                    };

                    void Date::applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry firstArg, double tza)
                    {
                        if (argc > 0)
                        {
                            // the arguments fill the time fields from firstArg on; extra ones are ignored
                            TimeHolder t(TimeValue, tza);
                            if (argc > (unsigned int)(Time_Entry_Count - firstArg))
                            {
                                argc = Time_Entry_Count - firstArg;
                            }

                            if (!argv[0].Convert2Number(t.Entries[firstArg]))
                            {
                                return;
                            }
                            if (argc >= 2)
                            {
                                if (!argv[1].Convert2Number(t.Entries[firstArg + 1]))
                                {
                                    return;
                                }
                            }
                            if (argc >= 3)
                            {
                                if (!argv[2].Convert2Number(t.Entries[firstArg + 2]))
                                {
                                    return;
                                }
                            }
                            if (argc >= 4)
                            {
                                if (!argv[3].Convert2Number(t.Entries[firstArg + 3]))
                                {
                                    return;
                                }
                            }
                            TimeValue = t.MakeDate();
                        }
                        result.SetNumber(TimeValue);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a41d0
