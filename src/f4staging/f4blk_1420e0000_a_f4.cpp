// src/f4staging/f4blk_1420e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420ea1f0
namespace f4m_1420ea1f0 {
// src: PC_PDB_2019 0x1420ea1f0 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class Object;
            class Multiname;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the reference
            // count and state word follows a gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, member Index)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}

            private:
                unsigned long Index;
            };

            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, GetNextPropertyName)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

                        unsigned char unknown028[0x58];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, member RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the destructor, the kind enumerators, GetKind,
            // IsNamespace, AsInt, GetNamespace, GetObject, the weak-reference and kind helpers, Release,
            // ReleaseWeakRef, ReleaseInternal, SetKind, Convert2Int32, SetSInt32, ToInt32Value)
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
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                bool IsNamespace() const { return GetKind() == kNamespace; }

                long& AsInt() { return value.VS._1.VInt; }
                Instances::fl::Namespace* GetNamespace() const { return value.VS._1.VNs; }
                Object* GetObject() const { return value.VS._1.VObj; }

                CheckResult Convert2Int32(long& result) const;
                void SetSInt32(long v);

                // the value becomes an int, the converted number
                CheckResult ToInt32Value()
                {
                    bool ok = true;
                    long converted;

                    if (Convert2Int32(converted))
                        SetSInt32(converted);
                    else
                        ok = false;

                    return ok;
                }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    long VInt;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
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
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void ReleaseInternal();

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, base, the virtual slots 3 to 15 up to GetNextPropertyName); the slots 11 to 14
            // are named by position
            class Object : public GASRefCountBase
            {
            public:
                virtual void ObjectSlot3();
                virtual void ObjectSlot4();
                virtual void ObjectSlot5();
                virtual void ObjectSlot6();
                virtual void ObjectSlot7();
                virtual void ObjectSlot8();
                virtual void ObjectSlot9();
                virtual void ObjectSlot10();
                virtual void ObjectSlot11();
                virtual void ObjectSlot12();
                virtual void ObjectSlot13();
                virtual void ObjectSlot14();
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

                unsigned char unknown028[0x38];
            };

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Top0, Top1, PopBack)
            class VSBase
            {
            public:
                Value& Top0() const { return *pCurrent; }
                Value& Top1() const { return *(pCurrent - 1); }

                // the top value is destroyed and dropped
                __forceinline void PopBack()
                {
                    pCurrent->~Value();
                    --pCurrent;
                }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // the scratch an unsuccessful integer conversion hands out (a function-local static of the library)
            extern long DAT_146577cc8;

            // the value on the stack converted in place to the wanted type; on failure the flag is cleared
            template <typename T>
            T& ToType(Value& v, bool& success);

            template <>
            __forceinline long& ToType<long>(Value& v, bool& success)
            {
                success = success && v.ToInt32Value();
                return success ? v.AsInt() : DAT_146577cc8;
            }

            template <>
            __forceinline Value& ToType<Value>(Value& v, bool&)
            {
                return v;
            }

            // src: PDB 1.10.155 (struct, members _2 and _1, the constructor, IsOK; the instantiation for one popped value)
            template <int Count, typename First = Value, typename Second = First>
            struct SH2
            {
                __forceinline SH2(VSBase& stack)
                    : Success(true)
                    , _2(ToType<Second>(stack.Top0(), Success))
                    , _1(ToType<First>(stack.Top1(), Success))
                {
                    stack.PopBack();
                }

                bool IsOK() const { return Success; }

            private:
                bool Success;

            public:
                Second _2;
                First& _1;

            private:
                SH2& operator=(const SH2&);
            };

            // src: PDB 1.10.155 (class, members OpStack, exec_nextname); the members between are gaps
            class VM
            {
            public:
                void exec_nextname();

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x270];
            };

            // src: PC_PDB_2019 0x1420ea1f0 (function name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_nextname()
            {
                SH2<1, Value, long> popped(OpStack);

                if (popped.IsOK())
                {
                    if (popped._1.IsNamespace())
                        popped._1.GetNamespace()->GetNextPropertyName(popped._1, GlobalSlotIndex(popped._2));
                    else
                        popped._1.GetObject()->GetNextPropertyName(popped._1, GlobalSlotIndex(popped._2));
                }
            }
        }
    }
}
}   // namespace f4m_1420ea1f0

// @f4 0x1420ea420
namespace f4m_1420ea420 {
// src: PC_PDB_2019 0x1420ea420 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class Object;
            class Multiname;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the reference
            // count and state word follows a gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, member Index)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}

            private:
                unsigned long Index;
            };

            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, GetNextPropertyName)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

                        unsigned char unknown028[0x58];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, member RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the destructor, the kind enumerators, GetKind,
            // IsNamespace, AsInt, GetNamespace, GetObject, the weak-reference and kind helpers, Release,
            // ReleaseWeakRef, ReleaseInternal, SetKind, Convert2Int32, SetSInt32, ToInt32Value)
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
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                bool IsNamespace() const { return GetKind() == kNamespace; }

                long& AsInt() { return value.VS._1.VInt; }
                Instances::fl::Namespace* GetNamespace() const { return value.VS._1.VNs; }
                Object* GetObject() const { return value.VS._1.VObj; }

                CheckResult Convert2Int32(long& result) const;
                void SetSInt32(long v);

                // the value becomes an int, the converted number
                CheckResult ToInt32Value()
                {
                    bool ok = true;
                    long converted;

                    if (Convert2Int32(converted))
                        SetSInt32(converted);
                    else
                        ok = false;

                    return ok;
                }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    long VInt;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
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
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void ReleaseInternal();

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, base, the virtual slots 3 to 17 up to GetNextPropertyValue); the slots 11 to 14
            // are named by position
            class Object : public GASRefCountBase
            {
            public:
                virtual void ObjectSlot3();
                virtual void ObjectSlot4();
                virtual void ObjectSlot5();
                virtual void ObjectSlot6();
                virtual void ObjectSlot7();
                virtual void ObjectSlot8();
                virtual void ObjectSlot9();
                virtual void ObjectSlot10();
                virtual void ObjectSlot11();
                virtual void ObjectSlot12();
                virtual void ObjectSlot13();
                virtual void ObjectSlot14();
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

                unsigned char unknown028[0x38];
            };

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Top0, Top1, PopBack)
            class VSBase
            {
            public:
                Value& Top0() const { return *pCurrent; }
                Value& Top1() const { return *(pCurrent - 1); }

                // the top value is destroyed and dropped
                __forceinline void PopBack()
                {
                    pCurrent->~Value();
                    --pCurrent;
                }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // the scratch an unsuccessful integer conversion hands out (a function-local static of the library)
            extern long DAT_146577cc8;

            // the value on the stack converted in place to the wanted type; on failure the flag is cleared
            template <typename T>
            T& ToType(Value& v, bool& success);

            template <>
            __forceinline long& ToType<long>(Value& v, bool& success)
            {
                success = success && v.ToInt32Value();
                return success ? v.AsInt() : DAT_146577cc8;
            }

            template <>
            __forceinline Value& ToType<Value>(Value& v, bool&)
            {
                return v;
            }

            // src: PDB 1.10.155 (struct, members _2 and _1, the constructor, IsOK; the instantiation for one popped value)
            template <int Count, typename First = Value, typename Second = First>
            struct SH2
            {
                __forceinline SH2(VSBase& stack)
                    : Success(true)
                    , _2(ToType<Second>(stack.Top0(), Success))
                    , _1(ToType<First>(stack.Top1(), Success))
                {
                    stack.PopBack();
                }

                bool IsOK() const { return Success; }

            private:
                bool Success;

            public:
                Second _2;
                First& _1;

            private:
                SH2& operator=(const SH2&);
            };

            // src: PDB 1.10.155 (class, members OpStack, exec_nextvalue); the members between are gaps
            class VM
            {
            public:
                void exec_nextvalue();

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x270];
            };

            // src: PC_PDB_2019 0x1420ea420 (function name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_nextvalue()
            {
                SH2<1, Value, long> popped(OpStack);

                if (popped.IsOK())
                {
                    if (popped._1.IsNamespace())
                        popped._1.GetNamespace()->GetNextPropertyValue(popped._1, GlobalSlotIndex(popped._2));
                    else
                        popped._1.GetObject()->GetNextPropertyValue(popped._1, GlobalSlotIndex(popped._2));
                }
            }
        }
    }
}
}   // namespace f4m_1420ea420
