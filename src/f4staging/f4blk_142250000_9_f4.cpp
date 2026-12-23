// src/f4staging/f4blk_142250000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142259a00
namespace f4m_142259a00 {
// src: PC_PDB_2019 0x142259a00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, union, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Element, int Id, class Sizing>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Element& operator[](unsigned __int64 index) const { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
    };

    struct ArrayDefaultPolicy;

    namespace GFx
    {
        // src: PDB 1.10.155 (members, Release)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (class, member, DoNotCheck)
            class CheckResult
            {
            public:
                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructor, destructor, Assign for a whole and a
            // floating-point number, SetKind, the conversion to double, Convert2Int32, GetUndefined, Release and the
            // helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInt = 2,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(long number) : VInt(number) {}
                    VU(double number) : VNumber(number) {}

                    long VInt;
                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void Assign(long number)
                {
                    Release();
                    SetKind(kInt);
                    value = number;
                }

                void Assign(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                operator double() const { return value.VNumber; }

                CheckResult Convert2Int32(long& converted) const;

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eArgumentError = 0x7df
                };

                class Error
                {
                public:
                    Error(ErrorID code, VM& machine);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d83e0(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (class, member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class): only its size is needed here
            class ArrayBase
            {
            private:
                uint8_t unknown000[0x18];
            };

            // src: PDB 1.10.155 (base, member, GetSize, Get)
            template <class Element>
            class VectorBase : public ArrayBase
            {
            public:
                unsigned long GetSize() const { return static_cast<unsigned long>(ValueA.GetSize()); }

                void Get(unsigned long position, Value& item) const
                {
                    if (position < GetSize())
                        item.Assign(ValueA[position]);
                }

            private:
                ArrayDH<Element, 2, ArrayDefaultPolicy> ValueA;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, member, GetVM): only the traits are used here
                    class Object
                    {
                    public:
                        VM& GetVM() const { return pTraits->GetVM(); }

                    private:
                        uint8_t unknown000[0x28];
                        Traits* pTraits;
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_vec
                {
                    // src: PDB 1.10.155 (member, lengthGet in both forms, Get)
                    class Vector_int : public fl::Object
                    {
                    public:
                        void lengthGet(unsigned long& length);
                        unsigned long lengthGet()
                        {
                            unsigned long length;
                            lengthGet(length);
                            return length;
                        }
                        void Get(unsigned long position, Value& item) const { V.Get(position, item); }

                    private:
                        VectorBase<long> V;
                    };

                    // src: PDB 1.10.155 (member, lengthGet in both forms, Get); the out-parameter lengthGet through its
                    // placeholder (the linker folded it with Vector_object's, under whose name the shared map lists the
                    // address)
                    class Vector_double : public fl::Object
                    {
                    public:
                        void FUN_1422cfb50(unsigned long& length);   // Vector_double::lengthGet (src: PDB 1.10.155)
                        unsigned long lengthGet()
                        {
                            unsigned long length;
                            FUN_1422cfb50(length);
                            return length;
                        }
                        void Get(unsigned long position, Value& item) const { V.Get(position, item); }

                    private:
                        VectorBase<double> V;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (moveTo, lineTo and curveTo in both forms and their parameters, drawPath and its
                    // parameters)
                    class Graphics : public fl::Object
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX, double anchorY);
                        void curveTo(double controlX, double controlY, double anchorX, double anchorY);
                        void lineTo(const Value& result, double x, double y);
                        void lineTo(double x, double y);
                        void moveTo(const Value& result, double x, double y);
                        void moveTo(double x, double y) { moveTo(Value::GetUndefined(), x, y); }

                        void drawPath(const Value& result, fl_vec::Vector_int* commands, fl_vec::Vector_double* data,
                                      const ASString& winding);
                    };

                    // ActionScript's Graphics.drawPath: draws the commands (0 none, 1 move, 2 line, 3 curve; 4 and 5 are
                    // the wide move and line, which skip two numbers first), each taking its coordinates from data in
                    // turn. An unknown command or too few numbers throws an ArgumentError.
                    void Graphics::drawPath(const Value& result, fl_vec::Vector_int* commands, fl_vec::Vector_double* data,
                                            const ASString& winding)
                    {
                        unsigned long commandCount = commands->lengthGet();
                        unsigned long dataCount = data->lengthGet();
                        unsigned long dataIndex = 0;
                        for (unsigned long index = 0; index < commandCount; ++index)
                        {
                            Value v;
                            long c;
                            commands->Get(index, v);
                            v.Convert2Int32(c).DoNotCheck();
                            switch (c)
                            {
                            case 0:
                                break;
                            case 4:
                                // a wide move: skip the two extra numbers, then move
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    dataIndex += 2;
                                }
                            case 1:
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    Value x, y;
                                    data->Get(dataIndex++, x);
                                    data->Get(dataIndex++, y);
                                    moveTo(x, y);
                                }
                                break;
                            case 5:
                                // a wide line: skip the two extra numbers, then draw the line
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    dataIndex += 2;
                                }
                            case 2:
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    Value x, y;
                                    data->Get(dataIndex++, x);
                                    data->Get(dataIndex++, y);
                                    lineTo(x, y);
                                }
                                break;
                            case 3:
                                {
                                    if (dataIndex + 4 > dataCount)
                                        goto invalid_arg;
                                    Value controlX, controlY, anchorX, anchorY;
                                    data->Get(dataIndex++, controlX);
                                    data->Get(dataIndex++, controlY);
                                    data->Get(dataIndex++, anchorX);
                                    data->Get(dataIndex++, anchorY);
                                    curveTo(controlX, controlY, anchorX, anchorY);
                                }
                                break;
                            default:
                                GetVM().FUN_1420d83e0(VM::Error(VM::eArgumentError, GetVM()));
                                return;
                            }
                        }
                        return;
                    invalid_arg:
                        GetVM().FUN_1420d83e0(VM::Error(VM::eArgumentError, GetVM()));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142259a00
