// src/f4staging/f4blk_142160000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14216fe00
namespace f4m_14216fe00 {
// src: PC_PDB_2019 0x14216fe00 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, constructor from a node, destructor)
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (members, GetStringManager)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASStringManager* GetStringManager() const { return pStringManager; }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (the builtin string kind; only its name is used here)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, Hint, unions, constructor, destructor, kind and release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9,
                    kString = 10
                };

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined), Bonus() {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsString() const { return GetKind() == kString; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                double AsNumber() const { return value.VNumber; }
                ASStringNode* AsStringNode() const { return value.VS._1.VStr; }
                ASString AsString() const { return ASString(AsStringNode()); }

                CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const;
                CheckResult ToNumberValue();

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

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (slots, member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                virtual void unknownVirtual000();
                virtual ~Object();

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown008[0x20];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, Parser, AS3Constructor and the static helpers)
                    class Date : public Object
                    {
                    public:
                        struct Parser
                        {
                            Parser(const char* str);
                            double MakeDate(int localTZA) const;

                            bool Valid;
                            uint8_t unknown001[0x27];
                        };

                        static void GetCurrentTimeValue(double* timeValue, int* localTZA);
                        static double TimeClip(double time);
                        static double decodeUTCArgs(unsigned int argc, const Value* const argv, double localTZA);

                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                        int LocalTZA;
                        bool UseDST;
                        double TimeValue;
                    };

                    void Date::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        GetCurrentTimeValue(&TimeValue, &LocalTZA);

                        switch (argc)
                        {
                        case 0:
                            // without arguments the date is now, with daylight saving applied
                            UseDST = true;
                            break;
                        case 1:
                            {
                                // one argument: a date string to parse, or else a time value
                                Value arg;
                                if (!argv[0].Convert2PrimitiveValueUnsafe(*GetStringManager().GetStringManager(), arg,
                                                                          Value::hintString))
                                {
                                    return;
                                }

                                if (arg.IsString())
                                {
                                    Parser parsedDate(arg.AsString().ToCStr());
                                    TimeValue = parsedDate.MakeDate(LocalTZA);
                                }
                                else
                                {
                                    if (!arg.ToNumberValue())
                                    {
                                        return;
                                    }
                                    TimeValue = TimeClip(arg.AsNumber());
                                }
                            }
                            break;
                        default:
                            // year, month and the optional fields, taken as local time
                            TimeValue = decodeUTCArgs(argc, argv, (double)LocalTZA);
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14216fe00

// @f4 0x14216ff50
namespace f4m_14216ff50 {
struct HeapDispatch {
  void *operations[12];
  void (*Free)(void *, void *);
};
struct HeapInstance {
  HeapDispatch *dispatch;
};
extern HeapInstance *DAT_146577eb0;
extern void FUN_1420c6790(const void *);

namespace Scaleform {
class String {
public:
  struct DataDesc {
    size_t Size;
    volatile long RefCount;
  };
  size_t HeapTypeBits;
  DataDesc *data() const {
    return reinterpret_cast<DataDesc *>(HeapTypeBits & ~size_t(3));
  }
  bool IsEmpty() const { return !(data()->Size & 0x7fffffffffffffffULL); }
  String GetPath() const;
  void operator=(const String &);
  ~String() {
    DataDesc *p = data();
    if (!_InterlockedDecrement(&p->RefCount))
      DAT_146577eb0->dispatch->Free(DAT_146577eb0, p);
  }
};
namespace GFx {
namespace AS3 {
class VM;
class VMAppDomain;
template <class T> class SPtr {
public:
  T *pObject;
  ~SPtr() {
    if (pObject && !(reinterpret_cast<size_t>(pObject) & 1))
      pObject->Release();
  }
  SPtr &operator=(const SPtr &other) {
    if (&other != this) {
      if (other.pObject)
        other.pObject->AddRef();
      if (pObject) {
        if (reinterpret_cast<size_t>(pObject) & 1)
          pObject =
              reinterpret_cast<T *>(reinterpret_cast<size_t>(pObject) - 1);
        else
          pObject->Release();
      }
      pObject = other.pObject;
    }
    return *this;
  }
};
class VMAppDomain {
  char gcState[32];
  unsigned RefCount;

public:
  void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      FUN_1420c6790(this);
    }
  }
  SPtr<VMAppDomain> AddNewChild(VM &);
};
namespace Abc {
struct File {
  char fileState[24];
  String Source;
  const String &GetSource() const { return Source; }
};
} // namespace Abc
struct VMAbcFile {
  char fileState[152];
  Abc::File *File;
  const Abc::File &GetAbcFile() const { return *File; }
};
struct CallFrame {
  char frameState[40];
  VMAbcFile *pFile;
  char executionState[88];
  const VMAbcFile &GetFile() const { return *pFile; }
};
class CallStackPages {
public:
  char allocatorBase;
  size_t Size, NumPages, MaxPages;
  CallFrame **Pages;
  size_t GetSize() const { return Size; }
  const CallFrame &operator[](size_t i) const { return Pages[i >> 6][i & 63]; }
  const CallFrame &Back() const { return (*this)[GetSize() - 1]; }
};
class VM {
public:
  char runtimeState[232];
  CallStackPages CallStack;
  VMAppDomain &GetFrameAppDomain() const;
  const CallFrame &GetCurrCallFrame() const { return CallStack.Back(); }
};
class Traits {
public:
  char traitState[128];
  VM *pVM;
};
class Object {
public:
  char gcState[32];
  Traits *pTraits;
  void *DynAttrs, *pUserDataHolder;
  virtual void AS3Constructor(unsigned, const class Value *);
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  Object *pObject;
  size_t extra;
  bool IsObject() const {
    unsigned kind = Flags & 31;
    return kind >= 12 && kind <= 15;
  }
};
namespace Instances {
namespace fl {
class Domain : public Object {
public:
  virtual void AS3Constructor(unsigned argc, const Value *argv);
  SPtr<VMAppDomain> VMDomain;
  String Path;
};

// src: PC_PDB_2019 0x14216ff50
void Domain::AS3Constructor(unsigned argc, const Value *argv) {
  VM &vm = *pTraits->pVM;
  if (argc && argv->IsObject() && argv->pObject &&
      pTraits == argv->pObject->pTraits) {
    Domain *parent = static_cast<Domain *>(argv->pObject);
    VMDomain = parent->VMDomain.pObject->AddNewChild(vm);
    if (parent->Path.IsEmpty()) {
      if (vm.CallStack.GetSize() > 0)
        Path =
            vm.GetCurrCallFrame().GetFile().GetAbcFile().GetSource().GetPath();
    } else {
      Path = parent->Path;
    }
  } else {
    VMDomain = vm.GetFrameAppDomain().AddNewChild(vm);
    if (vm.CallStack.GetSize() > 0)
      Path = vm.GetCurrCallFrame().GetFile().GetAbcFile().GetSource().GetPath();
  }
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216ff50
