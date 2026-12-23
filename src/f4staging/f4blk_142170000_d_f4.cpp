// src/f4staging/f4blk_142170000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14217d1b0
namespace f4m_14217d1b0 {
extern void FUN_1420c6890(void *);
extern double FUN_1421ae8c0();
namespace Scaleform { namespace GFx {
struct ASStringNode {
    const char *pData;
    void *pManager;
    ASStringNode *pLower;
    unsigned long RefCount, HashFlags, Size;
    void ReleaseNode();
};
class ASConstString {
public:
    ASStringNode *pNode;
    unsigned GetLength() const;
    ASStringNode *SubstringNode(int, int) const;
};
class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode *p) { pNode = p; ++pNode->RefCount; }
    ASString(const ASString &rhs) { pNode = rhs.pNode; ++pNode->RefCount; }
    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
    ~ASString() { ASStringNode *node = pNode; if (!--node->RefCount) node->ReleaseNode(); }
};
namespace AS3 {
struct ThunkInfo;
class CheckResult {
public:
    bool Result;
    ~CheckResult() {}
};
class Value {
public:
    unsigned long Flags;
    void *Bonus;
    union Payload { double number; void *pointers[2]; } value;
    explicit Value(double n) : Flags(4), Bonus(0) { value.number = n; }
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) ReleaseWeakRef();
            else FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef();
public:
    CheckResult Convert2String(ASString &) const;
    CheckResult Convert2Number(double &) const;
    void Assign(const ASString &);
    bool IsNaN() const {
        union Bits { double num; uint64_t bits; } b;
        b.num = value.number;
        return (b.bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
               (b.bits & 0xfffffffffffffULL) != 0;
    }
};
class StringManager {
public:
    ASStringNode *Builtins[65];
    struct Manager { char pool[64]; ASStringNode EmptyStringNode; } *pStringManager;
    ASStringNode *empty() const { return &pStringManager->EmptyStringNode; }
};
class VM {
public:
    void *vt;
    bool Initialized, InDestructor, LoadingAbcFile;
    StringManager &StringManagerRef;
};
namespace InstanceTraits { namespace fl {
class String {
public:
    static ASString StringSubstring(StringManager &sm, const ASString &self, int start, int length) {
        if (length == 0) return ASString(sm.empty());
        if (start < 0) start = 0;
        int len = self.GetLength();
        if (start >= len) return ASString(sm.empty());
        if (length < 0 || start + length > len) length = len - start;
        return self.Substring(start, start + length);
    }
    static void AS3substring(const ThunkInfo &, VM &, const Value &, Value &, unsigned, const Value *);
};
// src: PC_PDB_2019 0x14217d1b0
void String::AS3substring(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result,
                          unsigned argc, const Value *argv) {
    StringManager &strings = vm.StringManagerRef;
    ASString str(strings.empty());
    if (!_this.Convert2String(str).Result) return;
    unsigned length = str.GetLength();
    double start = 0.0, end = 2147483647.0;
    if (argc >= 1 && !argv[0].Convert2Number(start).Result) return;
    if (argc >= 2 && !argv[1].Convert2Number(end).Result) return;
    Value startValue(start);
    if (startValue.IsNaN()) start = FUN_1421ae8c0();
    Value endValue(end);
    if (endValue.IsNaN()) end = FUN_1421ae8c0();
    if (end == start) {
        result.Assign(ASString(strings.empty()));
    } else {
        int first = start > length ? static_cast<int>(length) : static_cast<int>(start);
        int last = end > length ? static_cast<int>(length) : static_cast<int>(end);
        if (last < first) { int tmp = first; first = last; last = tmp; }
        if (first < 0) first = 0;
        result.Assign(StringSubstring(strings, str, first, last - first));
    }
}
}}}}}
}   // namespace f4m_14217d1b0

// @f4 0x14217d5c0
namespace f4m_14217d5c0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class XMLSupport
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
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }

                        void AS3text(SPtr<XMLList>& result);

                        Pickable<XMLList> MakeList(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x14217d5c0
                    void XMLList::AS3text(SPtr<XMLList>& result)
                    {
                        InstanceTraits::Traits& itr = GetInstanceTraits();
                        Pickable<XMLList> list = MakeList(itr);
                        result = list;

                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->CollectChildren(list.GetPtr(), 2, 0);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217d5c0

// @f4 0x14217dc50
namespace f4m_14217dc50 {
namespace Scaleform
{
	namespace GFx
	{
		struct ASStringNode
		{
		public:
			void ReleaseNode();
			void AddRef() { ++RefCount; }
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASConstString
		{
		public:
			ASStringNode* ToLowerNode() const;
			ASStringNode* pNode;
		};

		class ASString : public ASConstString
		{
		public:
			explicit ASString(ASStringNode* node) { pNode = node; pNode->AddRef(); }
			~ASString() { pNode->Release(); }
		};

		struct ASStringManager
		{
			uint8_t unk00[0x40];
			ASStringNode EmptyStringNode;  // 40
		};

		namespace AS3
		{
			struct ThunkInfo;

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				operator bool() const { return Result; }
				bool Result;
			};

			struct StringManager
			{
				uint8_t unk00[0x208];
				ASStringManager* pStringManager;  // 208
				ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
			};

			class VM
			{
			public:
				StringManager& GetStringManager() const { return *pStringManager; }
				uint8_t unk00[0x10];
				StringManager* pStringManager;  // 10
			};

			class Value
			{
			public:
				CheckResult Convert2String(ASString& result) const;
				void Assign(const ASString& v);
			};

			namespace InstanceTraits
			{
				namespace fl
				{
					class String
					{
					public:
						static void AS3toLocaleLowerCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
					};

					// src: PC_PDB_2019 0x14217dc50
					void String::AS3toLocaleLowerCase(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*)
					{
						ASString thisStr = vm.GetStringManager().CreateEmptyString();
						if (_this.Convert2String(thisStr))
							result.Assign(ASString(thisStr.ToLowerNode()));
					}
				}
			}
		}
	}
}
}   // namespace f4m_14217dc50

// @f4 0x14217dd00
namespace f4m_14217dd00 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASConstString
{
public:
    ASStringNode* ToUpperNode() const;
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* node) throw() { pNode = node; ++pNode->refCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASString ToUpper() const { return ASString(ToUpperNode()); }
};

namespace AS3 {

struct ThunkInfo;

class CheckResult
{
public:
    ~CheckResult() throw() {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& value);
    char pad[0x20];
};

struct StringBuiltins
{
    char pad00[0x40];
    ASStringNode EmptyString;           // 0x40
};

struct StringManager
{
    char pad00[0x208];
    StringBuiltins* pBuiltins;          // 0x208
};

class VM
{
public:
    char pad00[0x10];
    StringManager& StringManagerRef;    // 0x10
};

namespace InstanceTraits { namespace fl {

class String
{
public:
    static void AS3toLocaleUpperCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14217dd00
void String::AS3toLocaleUpperCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    ASString thisStr(&vm.StringManagerRef.pBuiltins->EmptyString);
    if (_this.Convert2String(thisStr))
        result.Assign(thisStr.ToUpper());
}

}}

}}}
}   // namespace f4m_14217dd00
