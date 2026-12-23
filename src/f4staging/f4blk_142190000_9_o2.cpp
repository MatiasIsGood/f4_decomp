// src/f4staging/f4blk_142190000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421991c0
namespace f4m_1421991c0 {
extern double DAT_142ec3a88;
extern double DAT_142ec3ac8;

double FUN_142937abc(double value);
double FUN_142937ac2(double value, double divisor);

double FUN_1421991c0(double hours)
{
    double result = FUN_142937ac2(FUN_142937abc(hours / DAT_142ec3ac8), DAT_142ec3a88);

    if (0.0 > result)
        result += DAT_142ec3a88;

    return result;
}
}   // namespace f4m_1421991c0

// @f4 0x1421992d0
namespace f4m_1421992d0 {
// month-end day-of-year table, [leap][month]
extern const int DAT_142ebd610[2][12];

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Date
                    {
                    public:
                        static bool IsLeapYear(int year)
                        {
                            return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
                        }
                        static int MonthFromYearDay(int year, int dayWithinYear);
                    };

                    // src: PC_PDB_2019 0x1421992d0
                    int Date::MonthFromYearDay(int year, int dayWithinYear)
                    {
                        int leap = IsLeapYear(year) ? 1 : 0;
                        int month;
                        for (month = 0; month < 12; month++)
                        {
                            if (DAT_142ebd610[leap][month] > dayWithinYear)
                                break;
                        }
                        return month;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421992d0

// @f4 0x142199510
namespace f4m_142199510 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern double DAT_142c68010;
extern "C" double fmod(double, double);

double FUN_142199510(double time)
{
    double remainder = fmod(time, DAT_142c68010);
    if (remainder < 0.0)
        remainder += DAT_142c68010;
    return remainder;
}
}   // namespace f4m_142199510

// @f4 0x142199590
namespace f4m_142199590 {
// Empty stub: returns immediately without touching any state.
void FUN_142199590() {
}
}   // namespace f4m_142199590

// @f4 0x1421995a0
namespace f4m_1421995a0 {
namespace Scaleform
{
struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorLH;
template<class T, class A, class P> struct ArrayData
{
    T* Data;
    size_t Size;
    size_t Capacity;
};
template<class D> class ArrayBase
{
public:
    D Data;
    void RemoveAt(size_t index);
};
template<class T, int Stat, class P> class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, P> > {};

namespace GFx
{
namespace ASUtils { bool IsWhiteSpace(unsigned long code); }

struct ASStringNode
{
    const char* pData;
    unsigned char nodeState[24];
    unsigned int Size;
};
class ASString
{
public:
    ASStringNode* pNode;
    void Append(const ASString& other);

};

namespace AS3
{
template<class T> class SPtr
{
public:
    T* pObject;
};

namespace Instances { namespace fl {
class XML
{
public:
    // Earlier virtual slots precede the node-kind query.
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    enum Kind { TextNode = 2 };
    virtual Kind GetKind() const;
    unsigned char objectState[56];
    ASString Text;
    unsigned char xmlState[8];
};
class Namespace;
class XMLAttr;
class XMLElement : public XML
{
public:
    virtual void Normalize();
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x1421995a0
void XMLElement::Normalize()
{
    XML* previous = 0;
    size_t count = Children.Data.Size;
    for (size_t i = 0; i < count; ++i)
    {
        XML* child = Children.Data.Data[i].pObject;
        if (child->GetKind() == XML::TextNode)
        {
            if (previous)
            {
                if (child->Text.pNode->Size != 0)
                    previous->Text.Append(child->Text);
                Children.RemoveAt(i);
                --i;
                --count;
            }
            else
            {
                bool whitespaceOnly = true;
                if (child->Text.pNode->Size != 0)
                {
                    for (unsigned int j = 0; j < child->Text.pNode->Size; ++j)
                    {
                        if (!ASUtils::IsWhiteSpace(child->Text.pNode->pData[j]))
                        {
                            whitespaceOnly = false;
                            break;
                        }
                    }
                }
                if (whitespaceOnly)
                {
                    Children.RemoveAt(i);
                    --i;
                    --count;
                }
                else
                    previous = child;
            }
        }
        else
            previous = 0;
    }
}
} } } } }
}   // namespace f4m_1421995a0

// @f4 0x1421998b0
namespace f4m_1421998b0 {
struct XML_ParserStruct;
typedef XML_ParserStruct* XML_Parser;

enum XML_Status
{
    XML_STATUS_ERROR = 0,
    XML_STATUS_OK = 1
};

enum XML_Error
{
    XML_ERROR_NONE = 0,
    XML_ERROR_NO_MEMORY = 1,
    XML_ERROR_SYNTAX = 2,
    XML_ERROR_NO_ELEMENTS = 3,
    XML_ERROR_INVALID_TOKEN = 4,
    XML_ERROR_UNCLOSED_TOKEN = 5,
    XML_ERROR_PARTIAL_CHAR = 6,
    XML_ERROR_TAG_MISMATCH = 7,
    XML_ERROR_DUPLICATE_ATTRIBUTE = 8,
    XML_ERROR_JUNK_AFTER_DOC_ELEMENT = 9,
    XML_ERROR_UNCLOSED_CDATA_SECTION = 20,
    XML_ERROR_ABORTED = 35
};

extern "C" XML_Status XML_Parse(XML_Parser parser, const char* s, int len, int isFinal) throw();
extern "C" long XML_GetCurrentByteIndex(XML_Parser parser) throw();
// XML_GetErrorCode; the linker folded it with expat's errorProcessor
extern "C" XML_Error FUN_142355ff0(XML_Parser parser) throw();

namespace Scaleform
{
    typedef size_t UPInt;

    struct StringDataPtr
    {
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode() throw();

            void Release() throw()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() throw() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) throw() : Result(result) {}

                bool Result;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eOutOfMemoryError = 1000,
                    eXMLPrefixNotBound = 1085,
                    eXMLMarkupMustBeWellFormed = 1088,
                    eXMLMalformedElement = 1090,
                    eXMLUnterminatedCData = 1091,
                    eXMLUnterminatedElement = 1097,
                    eXMLDuplicateAttribute = 1104
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm) throw();

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e) throw();
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kNone,
                            kElement,
                            kText,
                            kComment,
                            kInstruction,
                            kAttr
                        };

                        virtual ~XML();
                        virtual void Slot08();
                        virtual void Slot10();
                        virtual void Slot18();
                        virtual void Slot20();
                        virtual void Slot28();
                        virtual void Slot30();
                        virtual void Slot38();
                        virtual void Slot40();
                        virtual void Slot48();
                        virtual void Slot50();
                        virtual void Slot58();
                        virtual void Slot60();
                        virtual void Slot68();
                        virtual void Slot70();
                        virtual void Slot78();
                        virtual void Slot80();
                        virtual void Slot88();
                        virtual void Slot90();
                        virtual void Slot98();
                        virtual void SlotA0();
                        virtual void SlotA8();
                        virtual void SlotB0();
                        virtual void SlotB8();
                        virtual void SlotC0();
                        virtual void SlotC8();
                        virtual Kind GetKind() const throw();
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        VM& GetVM() const { return *pVM; }

                        char Unknown00[0x80];
                        VM* pVM;
                    };
                }
            }

            template<class T>
            class ArrayDH_POD
            {
            public:
                UPInt GetSize() const { return Size; }
                const T& Back() const { return Data[Size - 1]; }

                T* Data;
                UPInt Size;
                UPInt Policy;
                void* pHeap;
            };

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone,
                    kElement
                };

                CheckResult Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw();

            private:
                void SetNodeKind(Kind k) throw();

                Kind GetCurrKind() const
                {
                    Kind kind = kNone;
                    if (KindStack.GetSize() != 0)
                        kind = KindStack.Back();
                    return kind;
                }

                char NsSep;
                Kind NodeKind;
                InstanceTraits::fl::XML& ITr;
                XML_Parser Parser;
                Instances::fl::XML* pCurrElem;
                void* RootElementsData;
                UPInt RootElementsSize;
                UPInt RootElementsPolicy;
                void* RootElementsHeap;
                ASString Text;
                ArrayDH_POD<Kind> KindStack;
            };

            // src: PC_PDB_2019 0x1421998b0
            CheckResult XMLParser::Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw()
            {
                const UPInt start = pos;
                bool result = XML_Parse(Parser, str.ToCStr() + start, static_cast<int>(str.GetSize() - start), true) == XML_STATUS_OK;
                bool updatePos = true;

                if (!result)
                {
                    const XML_Error code = FUN_142355ff0(Parser);
                    VM& vm = ITr.GetVM();
                    VM::ErrorID errorID = VM::eXMLMalformedElement;
                    const Kind kind = GetCurrKind();
                    bool throwError = true;

                    switch (code)
                    {
                    case XML_ERROR_NONE:
                        if (pos == start && pCurrElem && pCurrElem->GetKind() == Instances::fl::XML::kInstruction)
                        {
                            const UPInt size = str.GetSize() - start;
                            for (UPInt i = 0; i < size; ++i)
                            {
                                if (str.ToCStr()[i] == '?' && i + 1 < size && str.ToCStr()[i + 1] == '>')
                                {
                                    pos += i + 2;
                                    return true;
                                }
                            }
                        }
                        break;
                    case XML_ERROR_JUNK_AFTER_DOC_ELEMENT:
                        if (isList)
                        {
                            result = true;
                            throwError = false;
                        }
                        else if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            errorID = VM::eXMLMarkupMustBeWellFormed;
                        break;
                    case XML_ERROR_NO_MEMORY:
                        errorID = VM::eOutOfMemoryError;
                        break;
                    case XML_ERROR_TAG_MISMATCH:
                        if (kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        break;
                    case XML_ERROR_NO_ELEMENTS:
                        if (isList)
                        {
                            updatePos = false;
                            throwError = false;
                        }
                        if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            throwError = false;
                        break;
                    case XML_ERROR_DUPLICATE_ATTRIBUTE:
                        errorID = VM::eXMLDuplicateAttribute;
                        break;
                    case XML_ERROR_UNCLOSED_TOKEN:
                        errorID = VM::eXMLUnterminatedElement;
                        break;
                    case XML_ERROR_UNCLOSED_CDATA_SECTION:
                        errorID = VM::eXMLUnterminatedCData;
                        break;
                    case XML_ERROR_INVALID_TOKEN:
                        if (!pCurrElem)
                            throwError = false;
                        break;
                    case XML_ERROR_ABORTED:
                        updatePos = false;
                        throwError = false;
                        break;
                    default:
                        break;
                    }

                    if (throwError)
                        vm.ThrowUninitializedError(VM::Error(errorID, vm));
                }

                if (updatePos)
                    pos += XML_GetCurrentByteIndex(Parser);
                SetNodeKind(kNone);
                return result;
            }
        }
    }
}
}   // namespace f4m_1421998b0

// @f4 0x142199b20
namespace f4m_142199b20 {
// src: PC_PDB_2019 0x142199b20
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>;
		}
	}
}
}   // namespace f4m_142199b20

// @f4 0x142199b80
namespace f4m_142199b80 {
// src: PC_PDB_2019 0x142199b80
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Domain : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::Domain>;
		}
	}
}
}   // namespace f4m_142199b80

// @f4 0x142199be0
namespace f4m_142199be0 {
// src: PC_PDB_2019 0x142199be0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class MethodInd : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::MethodInd>;
		}
	}
}
}   // namespace f4m_142199be0

// @f4 0x142199c40
namespace f4m_142199c40 {
// src: PC_PDB_2019 0x142199c40

namespace Scaleform
{

namespace GFx { namespace AS3 {

template <class T> class SPtr;

// Reference-counted base of every ActionScript object.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;                     // 0x00
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

private:
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances { namespace fl {

class Namespace : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

}}

}}

// Holds an object whose reference the SPtr picks up.
template <class T>
class Pickable
{
    friend class GFx::AS3::SPtr<T>;

    T* pV;

public:
    explicit Pickable(T* p = 0) : pV(p) { }
};

namespace GFx { namespace AS3 {

// Smart pointer that owns one reference to an ActionScript object.
template <class T>
class SPtr
{
public:
    T* pObject;

    // Takes over the reference held by the pickable object.
    SPtr& Pick(Pickable<T> v);
};

template <class T>
SPtr<T>& SPtr<T>::Pick(Pickable<T> v)
{
    if (v.pV != pObject)
    {
        T* pold = pObject;
        if (pold)
        {
            if ((uintptr_t)pold & 1)
                pObject = (T*)((uintptr_t)pold - 1);
            else if (pold->RefCount & 0x3fffff)
            {
                pold->RefCount = pold->RefCount - 1;
                pold->ReleaseInternal();
            }
        }
        pObject = v.pV;
    }
    return *this;
}

}}

}

template class Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>;
}   // namespace f4m_142199c40

// @f4 0x142199ca0
namespace f4m_142199ca0 {
// src: PC_PDB_2019 0x142199ca0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Object : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::Object>;
		}
	}
}
}   // namespace f4m_142199ca0

// @f4 0x142199d00
namespace f4m_142199d00 {
// src: PC_PDB_2019 0x142199d00
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class Thunk : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::Thunk>;
		}
	}
}
}   // namespace f4m_142199d00

// @f4 0x142199d60
namespace f4m_142199d60 {
// src: PC_PDB_2019 0x142199d60
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class ThunkFunction : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::ThunkFunction>;
		}
	}
}
}   // namespace f4m_142199d60

// @f4 0x142199dc0
namespace f4m_142199dc0 {
// src: PC_PDB_2019 0x142199dc0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class VTableInd : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::VTableInd>;
		}
	}
}
}   // namespace f4m_142199dc0

// @f4 0x142199e20
namespace f4m_142199e20 {
// src: PC_PDB_2019 0x142199e20
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class XMLAttr : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>;
		}
	}
}
}   // namespace f4m_142199e20

// @f4 0x142199e80
namespace f4m_142199e80 {
// src: PC_PDB_2019 0x142199e80
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class XMLList : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList>;
		}
	}
}
}   // namespace f4m_142199e80

// @f4 0x142199ff0
namespace f4m_142199ff0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

class Function : public FunctionBase
{
};
}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    void Pick(Instances::Function* v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142199ff0
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::Function* v)
{
    Instances::Function* pValue = v;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}
}   // namespace f4m_142199ff0
