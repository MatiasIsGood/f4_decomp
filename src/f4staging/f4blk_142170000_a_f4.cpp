// src/f4staging/f4blk_142170000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14217a5a0
namespace f4m_14217a5a0 {
namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }
    private:
        T* pV;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            char pad0[0x18];
            unsigned int RefCount;

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        class ASString
        {
        public:
            ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        private:
            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, size_t len, unsigned long stringFlags);
        };

        namespace AS3
        {
            class Value;
        }
    }
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value*);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class StringManager
            {
            public:
                ASStringNode* CreateConstStringNode(const char* pstr, size_t len)
                {
                    return pStringManager->CreateConstStringNode(pstr, len, 0);
                }

                char pad0[0x208];
                ASStringManager* pStringManager;
            };

            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0
                };
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kThunk = 9
                };

                Value(bool v) : Flags(kBoolean), Bonus(0)
                {
                    value.VBool = v;
                }

                Value(long v) : Flags(kInt), Bonus(0)
                {
                    value.VInt = v;
                }

                bool IsWeakRef() const
                {
                    return ((Flags >> 9) & 1) != 0;
                }

                ~Value()
                {
                    if (static_cast<KindType>(Flags & 0x1f) > kThunk)
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            FUN_1420c6890(this);
                    }
                }

            private:
                void ReleaseWeakRef();

                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    long VInt;
                    double VNumber;
                } value;
            };

            template <int STAT>
            class RefCountBaseGC
            {
            public:
                void Release() const
                {
                    if ((RefCount & 0x3fffff) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

                char pad0[0x20];
                mutable unsigned int RefCount;
            };

            template <typename T>
            class SPtr
            {
            public:
                SPtr<T>& operator=(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0)
                                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                            else
                                pObject->Release();
                        }
                        pObject = v.GetPtr();
                    }
                    return *this;
                }

                T* pObject;
            };

            class VM;

            class Traits
            {
            public:
                char pad0[0x80];
                VM* pVM;
            };

            class Object : public RefCountBaseGC<328>
            {
            public:
                void AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a = SlotInfo::aNone);

                char pad24[4];
                Traits* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            class VM
            {
            public:
                Pickable<Instances::fl::Object> MakeObject() const;

                char pad0[0x10];
                StringManager* StringManagerRef;
            };

            class Class : public Object
            {
            public:
                char pad30[0x20];
            };

            namespace Classes
            {
                namespace fl
                {
                    class XML : public Class
                    {
                    public:
                        void AS3settings(SPtr<Instances::fl::Object>& result);

                        bool ignoreComments;
                        bool ignoreProcessingInstructions;
                        bool ignoreWhitespace;
                        bool prettyPrinting;
                        long prettyIndent;
                    };
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14217a5a0
void Scaleform::GFx::AS3::Classes::fl::XML::AS3settings(SPtr<Instances::fl::Object>& result)
{
    VM& vm = *pTraits->pVM;
    StringManager& sm = *vm.StringManagerRef;
    Pickable<Instances::fl::Object> obj = vm.MakeObject();
    result = obj;

    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("ignoreComments", 14)), Value(ignoreComments));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("ignoreProcessingInstructions", 28)), Value(ignoreProcessingInstructions));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("ignoreWhitespace", 16)), Value(ignoreWhitespace));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("prettyPrinting", 14)), Value(prettyPrinting));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("prettyIndent", 12)), Value(prettyIndent));
}
}   // namespace f4m_14217a5a0

// @f4 0x14217ab10
namespace f4m_14217ab10 {
// src: PC_PDB_2019 0x14217ab10 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetLength, SubstringNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetLength() const;
            ASStringNode* SubstringNode(int start, int end) const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor, Substring)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            struct ThunkInfo;

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (Number, conversions, Assign, operator=, layout)
            class Value
            {
            public:
                typedef double Number;

                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2Number(Number& result) const;

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Object
                    {
                    };

                    // src: PDB 1.10.155 (base, AS3slice)
                    class String : public Object
                    {
                    public:
                        static void AS3slice(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                             const Value* argv);
                    };

                    void String::AS3slice(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                          const Value* argv)
                    {
                        // the method is generic: any value converted to a string will do
                        StringManager& strings = vm.GetStringManager();
                        ASString thisStr = strings.CreateEmptyString();
                        if (!_this.Convert2String(thisStr))
                        {
                            return;
                        }

                        if (argc == 0)
                        {
                            result = thisStr;
                            return;
                        }

                        Value::Number startNumber;
                        Value::Number endNumber;
                        int length = static_cast<int>(thisStr.GetLength());
                        int start = 0;
                        int end = 0x7fffffff;

                        // an index past the end means the end, a negative one counts back from the end
                        if (argc >= 1)
                        {
                            if (!argv[0].Convert2Number(startNumber))
                            {
                                return;
                            }
                            start = (startNumber > length) ? length : static_cast<int>(startNumber);
                            if (start < 0)
                            {
                                start += length;
                            }
                        }
                        if (argc >= 2)
                        {
                            if (!argv[1].Convert2Number(endNumber))
                            {
                                return;
                            }
                            end = (endNumber > length) ? length : static_cast<int>(endNumber);
                            if (end < 0)
                            {
                                end += length;
                            }
                            if (end < start)
                            {
                                result = strings.CreateEmptyString();
                                return;
                            }
                        }

                        result = thisStr.Substring(start, end);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217ab10
