// src/f4staging/f4blk_142050000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14205d060
namespace f4m_14205d060 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    typedef long SInt32;
    typedef unsigned long UInt32;
}

// the dummy integers the stack helpers bind to when a conversion fails
extern Scaleform::SInt32 DAT_146577cc8;
extern Scaleform::UInt32 DAT_146577ccc;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                typedef double Number;

                enum KindType
                {
                    kUndefined = 0
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

                CheckResult Convert2Int32(SInt32& result) const;
                CheckResult Convert2UInt32(UInt32& result) const;
                void SetSInt32(SInt32 v);
                void SetUInt32(UInt32 v);
                SInt32& AsInt() { return value.VInt; }
                UInt32& AsUInt() { return value.VUInt; }

            private:
                void ReleaseInternal();

            public:
                unsigned Flags;
                union Extra
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    SInt32 VInt;
                    UInt32 VUInt;
                    Number VNumber;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            class VSBase
            {
            public:
                Value& Top0() const { return *pCurrent; }
                Value& Top1() const { return *(pCurrent - 1); }
                __forceinline void PopBack()
                {
                    pCurrent->ReleaseIfRefCounted();
                    --pCurrent;
                }

                Value* pCurrent;
            };

            template <typename T>
            T& ReadArg(Value& v, bool& success);

            __forceinline CheckResult ConvertUInt32(Value& v)
            {
                bool ok = false;
                UInt32 n;
                if (v.Convert2UInt32(n))
                {
                    v.SetUInt32(n);
                    ok = true;
                }
                return ok;
            }
            template <>
            __forceinline UInt32& ReadArg<UInt32>(Value& v, bool& success)
            {
                success = success && ConvertUInt32(v);
                return success ? v.AsUInt() : DAT_146577ccc;
            }

            __forceinline CheckResult ConvertInt32(Value& v)
            {
                bool ok = false;
                SInt32 n;
                if (v.Convert2Int32(n))
                {
                    v.SetSInt32(n);
                    ok = true;
                }
                return ok;
            }
            template <>
            __forceinline SInt32& ReadArg<SInt32>(Value& v, bool& success)
            {
                success = success && ConvertInt32(v);
                return success ? v.AsInt() : DAT_146577cc8;
            }

            template <int N, typename T1, typename T2>
            class SH2
            {
            public:
                SH2(VSBase& _stack);

                bool Success;
                T2 _2;
                T1& _1;
            };

            // src: PC_PDB_2019 0x14205d060
            template <int N, typename T1, typename T2>
            SH2<N, T1, T2>::SH2(VSBase& _stack)
                : Success(true)
                , _2(ReadArg<T2>(_stack.Top0(), Success))
                , _1(ReadArg<T1>(_stack.Top1(), Success))
            {
                _stack.PopBack();
            }

            template class SH2<1, UInt32, UInt32>;
        }
    }
}
}   // namespace f4m_14205d060

// @f4 0x14205d170
namespace f4m_14205d170 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

// the dummy number the stack helpers bind to when a conversion fails
extern double DAT_146577cd0;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                typedef double Number;

                enum KindType
                {
                    kUndefined = 0
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

                CheckResult Convert2NumberInline(Number& result) const;
                void SetNumber(Number v);
                Number& AsNumber() { return value.VNumber; }

            private:
                void ReleaseInternal();

            public:
                unsigned Flags;
                union Extra
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    Number VNumber;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            class VSBase
            {
            public:
                Value& Top0() const { return *pCurrent; }
                Value& Top1() const { return *(pCurrent - 1); }
                __forceinline void PopBack()
                {
                    pCurrent->ReleaseIfRefCounted();
                    --pCurrent;
                }

                Value* pCurrent;
            };

            __forceinline CheckResult ConvertNumber(Value& v)
            {
                bool ok = false;
                Value::Number n;
                const CheckResult res = v.Convert2NumberInline(n);
                if (res)
                {
                    v.SetNumber(n);
                    ok = true;
                }
                return ok;
            }
            __forceinline double& ReadNumber(Value& v, bool& success)
            {
                success = success && ConvertNumber(v);
                return success ? v.AsNumber() : DAT_146577cd0;
            }

            template <int N, typename T1, typename T2>
            class SH2
            {
            public:
                SH2(VSBase& _stack);

                bool Success;
                T2 _2;
                T1& _1;
            };

            // src: PC_PDB_2019 0x14205d170
            template <int N, typename T1, typename T2>
            SH2<N, T1, T2>::SH2(VSBase& _stack)
                : Success(true)
                , _2(ReadNumber(_stack.Top0(), Success))
                , _1(ReadNumber(_stack.Top1(), Success))
            {
                _stack.PopBack();
            }

            template class SH2<1, double, double>;
        }
    }
}
}   // namespace f4m_14205d170

// @f4 0x14205d290
namespace f4m_14205d290 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    typedef long SInt32;
    typedef unsigned long UInt32;
}

// the dummy integers the stack helpers bind to when a conversion fails
extern Scaleform::SInt32 DAT_146577cc8;
extern Scaleform::UInt32 DAT_146577ccc;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                typedef double Number;

                enum KindType
                {
                    kUndefined = 0
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

                CheckResult Convert2Int32(SInt32& result) const;
                CheckResult Convert2UInt32(UInt32& result) const;
                void SetSInt32(SInt32 v);
                void SetUInt32(UInt32 v);
                SInt32& AsInt() { return value.VInt; }
                UInt32& AsUInt() { return value.VUInt; }

            private:
                void ReleaseInternal();

            public:
                unsigned Flags;
                union Extra
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    SInt32 VInt;
                    UInt32 VUInt;
                    Number VNumber;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            class VSBase
            {
            public:
                Value& Top0() const { return *pCurrent; }
                Value& Top1() const { return *(pCurrent - 1); }
                __forceinline void PopBack()
                {
                    pCurrent->ReleaseIfRefCounted();
                    --pCurrent;
                }

                Value* pCurrent;
            };

            template <typename T>
            T& ReadArg(Value& v, bool& success);

            __forceinline CheckResult ConvertUInt32(Value& v)
            {
                bool ok = false;
                UInt32 n;
                if (v.Convert2UInt32(n))
                {
                    v.SetUInt32(n);
                    ok = true;
                }
                return ok;
            }
            template <>
            __forceinline UInt32& ReadArg<UInt32>(Value& v, bool& success)
            {
                success = success && ConvertUInt32(v);
                return success ? v.AsUInt() : DAT_146577ccc;
            }

            __forceinline CheckResult ConvertInt32(Value& v)
            {
                bool ok = false;
                SInt32 n;
                if (v.Convert2Int32(n))
                {
                    v.SetSInt32(n);
                    ok = true;
                }
                return ok;
            }
            template <>
            __forceinline SInt32& ReadArg<SInt32>(Value& v, bool& success)
            {
                success = success && ConvertInt32(v);
                return success ? v.AsInt() : DAT_146577cc8;
            }

            template <>
            __forceinline Value& ReadArg<Value>(Value& v, bool& success)
            {
                return v;
            }

            template <int N, typename T1, typename T2>
            class SH2
            {
            public:
                SH2(VSBase& _stack);

                bool Success;
                T2 _2;
                T1& _1;
            };

            // src: PC_PDB_2019 0x14205d290
            template <int N, typename T1, typename T2>
            SH2<N, T1, T2>::SH2(VSBase& _stack)
                : Success(true)
                , _2(ReadArg<T2>(_stack.Top0(), Success))
                , _1(ReadArg<T1>(_stack.Top1(), Success))
            {
                _stack.PopBack();
            }

            template class SH2<1, Value, SInt32>;
        }
    }
}
}   // namespace f4m_14205d290
