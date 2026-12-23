// src/f4staging/f4blk_142400000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142401de0
namespace f4m_142401de0 {
// src: PC_PDB_2019 0x142401de0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its virtual slots; the slots before Free are named by their offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const void* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const void* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, 0); }
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template, member pObject, the conversion to the pointer and the arrow)
    template <class ObjT>
    class Ptr
    {
    public:
        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    namespace GFx
    {
        class ASStringManager;
        class Movie;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, ToCStr, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class template, member Builtins, GetBuiltin); the table of built-in strings starts the object
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString GetBuiltin(Builtin b) const { return ASString(Builtins[b].pNode); }

            ASStringNodeHolder Builtins[Count];
        };

        // src: PDB 1.10.155 (class, the interface the movie calls back into for script calls; Callback is slot 1)
        class ExternalInterface
        {
        public:
            virtual ~ExternalInterface();
            virtual void Callback(Movie* pmovie, const char* methodName, const class Value* args, unsigned int argCount) = 0;
        };

        // src: PDB 1.10.155 (class, members up to the external interface handler (one gap), pExtIntfHandler)
        class Movie
        {
        public:
            virtual ~Movie();
        };

        class MovieImpl : public Movie
        {
        public:
            unsigned char unknown008[0x230];
            Ptr<ExternalInterface> pExtIntfHandler;
        };

        // src: PDB 1.10.155 (class, members pObjectInterface, Type and mValue and DataAux, the default constructor, the destructor)
        class Value
        {
        public:
            // src: PDB 1.10.155 (class, member pMovieRoot, ObjectRelease)
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();
                void ObjectRelease(Value* val, void* pdata);

                MovieImpl* pMovieRoot;
            };

            enum ValueType
            {
                VT_Undefined = 0
            };

            union ValueUnion
            {
                void* pData;
                double NValue;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
            ~Value()
            {
                // the managed flag is bit 6 of the type (a literal, the PDB lacks the enumerator)
                if (IsManagedValue())
                {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };

        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration, the first built-in string and the count)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0,
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, the output hook; Output is slot 1 and the message kinds are numbers)
            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Warning = 2
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg) = 0;
            };

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;
            class CheckResult;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the destructor, the kind enumerators, GetKind, SetUndefined,
            // Convert2String, Assign, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef)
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

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void SetUndefined()
                {
                    Release();
                    Flags &= ~0x1fu;
                }

                CheckResult Convert2String(GFx::ASString& result) const;

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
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

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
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

            // src: PDB 1.10.155 (class, members StringManagerRef and UI, GetStringManager, GetUI); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                FlashUI& GetUI() const { return UI; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[8];
                FlashUI& UI;
                unsigned char unknown028[0x2a8];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot); the members after the virtual table slots are gaps
            class MovieRoot;

            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

            private:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
            class ASMovieRootBase
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            private:
                unsigned char unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            // src: PDB 1.10.155 (class, base, member ExternalIntfRetVal, ASValue2GFxValue); the members before the value are one gap
            class MovieRoot : public ASMovieRootBase
            {
            public:
                void ASValue2GFxValue(const Value& value, GFx::Value* pdestVal) const;

                unsigned char unknown018[0x40];
                Value ExternalIntfRetVal;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM, GetStringManager)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            private:
                unsigned char unknown030[0x20];
            };

            namespace Classes
            {
                namespace fl_external
                {
                    // src: PDB 1.10.155 (class, base, call)
                    class ExternalInterface : public Class
                    {
                    public:
                        void call(Value& result, unsigned argc, const Value* const argv);
                    };

                    // written after the Scaleform GFx 4.3 source: with a handler installed the first argument is the method name (an empty string
                    // when there are no arguments) and the rest are converted into player values (on the stack up to ten, else in a heap block),
                    // the handler's callback runs, its return value becomes the result and the converted values are released; with no handler
                    // a warning is written to the UI and the result is undefined
                    void ExternalInterface::call(Value& result, unsigned argc, const Value* const argv)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        MovieRoot* proot = vm.GetMovieRoot();
                        MovieImpl* pmovie = proot->GetMovieImpl();

                        if (pmovie->pExtIntfHandler)
                        {
                            unsigned nArgs = 0;
                            ASString methodName(GetStringManager().GetBuiltin(AS3Builtin_empty_));
                            if (argc >= 1)
                            {
                                if (!argv[0].Convert2String(methodName))
                                    return;

                                nArgs = argc - 1;
                            }

                            enum { NumValuesOnStack = 10 };
                            void* argArrayOnStack[NumValuesOnStack * ((sizeof(GFx::Value) + sizeof(void*) - 1) / sizeof(void*))];
                            GFx::Value* pargArray;
                            if (nArgs > NumValuesOnStack)
                                pargArray = static_cast<GFx::Value*>(Memory::AllocAutoHeap(this, sizeof(GFx::Value) * nArgs));
                            else
                                pargArray = reinterpret_cast<GFx::Value*>(argArrayOnStack);

                            for (unsigned i = 0, n = nArgs; i < n; ++i)
                            {
                                const Value& val = argv[i + 1];
                                GFx::Value* pdestVal = new(&pargArray[i]) GFx::Value;
                                proot->ASValue2GFxValue(val, pdestVal);
                            }

                            proot->ExternalIntfRetVal.SetUndefined();

                            pmovie->pExtIntfHandler->Callback(pmovie, methodName.IsEmpty() ? 0 : methodName.ToCStr(), pargArray, nArgs);

                            result = proot->ExternalIntfRetVal;

                            for (unsigned i = 0, n = nArgs; i < n; ++i)
                            {
                                pargArray[i].~Value();
                            }
                            if (nArgs > NumValuesOnStack)
                            {
                                Memory::Free(pargArray);
                            }
                        }
                        else
                        {
                            vm.GetUI().Output(FlashUI::Output_Warning, "Warning: ExternalInterface.call - handler is not installed.\n");
                            result.SetUndefined();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142401de0
