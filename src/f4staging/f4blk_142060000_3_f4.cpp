// src/f4staging/f4blk_142060000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420630e0
namespace f4m_1420630e0 {
// src: PC_PDB_2019 0x1420630e0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the array policy)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, members Data, Size and Policy; the heap pointer after them, GetSize)
    template <class T, int Tag, class PolicyType>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
        void* pHeap;
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr);
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                unsigned char unknown000[0x20];
            };

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Decrement,
            // IsRefCntZero, Release, ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks
            // the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const;

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr, Set,
            // the assignment from another pointer, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);

                SPtr& Set(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();

                        pObject = other.pObject;
                    }

                    return *this;
                }

                SPtr& operator=(const SPtr& other) { return Set(other); }
                SPtr& operator=(T* p) { return SetPtr(p); }

                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, members pCurrent and pStack, GetFirst, the reserve call)
            class ValueStack
            {
            public:
                Value* GetFirst() const { return pStack; }

                void Reserve(unsigned short num);

            private:
                Value* pCurrent;
                Value* pStack;
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, the reserve call); the members are one gap
            class ValueRegisterFile
            {
            public:
                void Reserve(unsigned short num);

                unsigned char unknown000[0x28];
            };

            // src: PDB 1.10.155 (class, members OpStack, Registers, ScopeStack and DefXMLNamespace, GetRegisters,
            // GetScopeStack, GetDefXMLNamespace, SetDefXMLNamespace and the nested ResourceGuard); the members between are gaps
            class VM
            {
            public:
                typedef ValueStack OpStackType;
                typedef ValueRegisterFile RegistersType;
                typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;

                RegistersType& GetRegisters() { return Registers; }
                ScopeStackType& GetScopeStack() { return ScopeStack; }

                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }
                void SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns) { DefXMLNamespace = ns; }

                class ResourceGuard
                {
                public:
                    ResourceGuard(VM& vm, unsigned short osn, unsigned short rn);

                private:
                    const unsigned short RegNum;
                    unsigned __int64 ScopeStackBaseInd;
                    VM& VMRef;
                    Value* PrevFirstStackPos;
                    SPtr<Instances::fl::Namespace> DefXMLNamespace;
                };

                unsigned char unknown000[0x40];
                OpStackType OpStack;
                RegistersType Registers;
                ScopeStackType ScopeStack;
                unsigned char unknown0a8[0x1d8];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                unsigned char unknown288[0x40];
            };

            // src: PC_PDB_2019 0x1420630e0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            VM::ResourceGuard::ResourceGuard(VM& vm, unsigned short osn, unsigned short rn)
                : RegNum(rn)
                , VMRef(vm)
            {
                VM::OpStackType& opStack = VMRef.OpStack;
                VM::RegistersType& registers = VMRef.GetRegisters();
                VM::ScopeStackType& scopeStack = VMRef.GetScopeStack();

                PrevFirstStackPos = opStack.GetFirst();
                opStack.Reserve(osn);

                registers.Reserve(RegNum);

                ScopeStackBaseInd = scopeStack.GetSize();

                // The current default XML namespace is kept and cleared
                DefXMLNamespace = vm.GetDefXMLNamespace();
                vm.SetDefXMLNamespace(0);
            }
        }
    }
}
}   // namespace f4m_1420630e0
