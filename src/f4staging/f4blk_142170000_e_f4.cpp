// src/f4staging/f4blk_142170000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14217e6e0
namespace f4m_14217e6e0 {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};
	template <class T, int SID> struct AllocatorDH {};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH
	{
		void Resize(size_t newSize);
		T* Data;
		size_t Size;
		size_t Policy;
	};

	namespace GFx
	{
		class ASStringNode
		{
		public:
			void ReleaseNode();
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		namespace AS3
		{
			class VM
			{
			public:
				enum ErrorID { eVectorFixedError = 1126, eInvokeOnIncompatibleObjectError = 1058 };

				class Error
				{
				public:
					Error(ErrorID id, VM& vm);
					ErrorID ID;
					ASString Message;
				};

				void ThrowSecurityError(const Error& e);
				void ThrowUninitializedError(const Error& e);
			};

			struct ThunkInfo;

			class Value
			{
			public:
				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				bool IsString() const { return (Flags & 0x1F) == 10; }
				void Assign(const Value& other);
				uint32_t Flags;
			};

			namespace InstanceTraits
			{
				namespace fl
				{
					class String
					{
					public:
						static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
					};

					// src: PC_PDB_2019 0x14217e6e0
					void String::AS3toString(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*)
					{
						if (!_this.IsString())
							vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
						else
							result.Assign(_this);
					}
				}
			}
		}
	}
}
}   // namespace f4m_14217e6e0

// @f4 0x14217e7f0
namespace f4m_14217e7f0 {
namespace Scaleform
{
class MemoryHeap;

typedef size_t UPInt;

// A growable character buffer allocated from a memory heap.
class StringBuffer
{
public:
    explicit StringBuffer(MemoryHeap* apHeap);
    ~StringBuffer();

    const char* ToCStr() const;
    UPInt GetSize() const { return Size; }

    char* pData;
    UPInt Size;
    UPInt BufferSize;
    UPInt GrowSize;
    bool LengthIsSize;
    MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release();
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* apString, UPInt auiLength);
};

void FUN_1421aca00(ASStringNode* apNode);

inline void ASStringNode::Release()
{
    if (--RefCount == 0)
        FUN_1421aca00(this);
}

class ASString
{
public:
    explicit ASString(ASStringNode* apNode) : pNode(apNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString& operator=(const ASString& arOther)
    {
        arOther.pNode->AddRef();
        pNode->Release();
        pNode = arOther.pNode;
        return *this;
    }

    ASStringNode* pNode;
};

struct StringManagerHolder
{
    ASString CreateString(const char* apString, UPInt auiLength)
    {
        return ASString(pStringManager->CreateStringNode(apString, auiLength));
    }

    uint8_t aHeader[0x208];
    ASStringManager* pStringManager;
};

namespace AS3
{
struct VM
{
    void* pVTable;
    void* pReserved;
    StringManagerHolder* pStringManagerRef;
    void* aReserved[3];
    MemoryHeap* pMemoryHeap;
};

struct Traits
{
    uint8_t aHeader[0x80];
    VM* pVM;
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    enum Kind { kNone, kElement, kText, kComment, kInstruction, kAttr };

    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void ToString(StringBuffer& arBuf, int32_t aiIdent);
    virtual void Slot25();
    virtual Kind GetKind() const;
    virtual void Slot27();
    virtual bool HasSimpleContent() const;
};

class XMLList
{
public:
    void AS3toString(ASString& result);
    bool HasSimpleContent() const;
    VM& GetVM() const { return *pTraits->pVM; }

    void* pVTable;
    void* aGCHeader[4];
    Traits* pTraits;
    void* aObjectFields[2];
    void* TargetObject;
    ASStringNode* TargetProperty;
    void* TargetNamespace;
    XML** pListData;
    UPInt uiListSize;
    UPInt uiListPolicy;
};

void FUN_14217eef0(XMLList* apList, ASString& result);

inline bool XMLList::HasSimpleContent() const
{
    const UPInt uiSize = uiListSize;
    if (uiSize == 0)
        return true;
    if (uiSize == 1)
        return pListData[0]->HasSimpleContent();
    for (UPInt i = 0; i < uiSize; ++i)
    {
        if (pListData[i]->GetKind() == XML::kElement)
            return false;
    }
    return true;
}
}
}
}
}

extern const char DAT_142c4bb83[];

inline const char* StringBuffer::ToCStr() const
{
    return pData ? pData : DAT_142c4bb83;
}

}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3::Instances::fl;

// src: PC_PDB_2019 0x14217e7f0
void XMLList::AS3toString(ASString& result)
{
    bool bSimpleContent = true;
    const UPInt uiSize = uiListSize;
    switch (uiSize)
    {
    case 0:
        break;
    case 1:
        bSimpleContent = pListData[0]->HasSimpleContent();
        break;
    default:
        for (UPInt i = 0; i < uiSize; ++i)
        {
            if (pListData[i]->GetKind() == XML::kElement)
            {
                bSimpleContent = false;
                break;
            }
        }
        break;
    }

    if (!bSimpleContent)
    {
        FUN_14217eef0(this, result);
        return;
    }

    AS3::VM& vm = GetVM();
    StringBuffer buf(vm.pMemoryHeap);
    const UPInt uiCount = uiListSize;
    for (UPInt i = 0; i < uiCount; ++i)
    {
        XML* pXml = pListData[i];
        XML::Kind eKind = pXml->GetKind();
        if (eKind != XML::kComment && eKind != XML::kInstruction)
            pXml->ToString(buf, 0);
    }
    const char* pString = buf.ToCStr();
    const UPInt uiLength = buf.GetSize();
    ASStringManager* pManager = vm.pStringManagerRef->pStringManager;
    result = ASString(pManager->CreateStringNode(pString, uiLength));
}
}   // namespace f4m_14217e7f0

// @f4 0x14217ee30
namespace f4m_14217ee30 {
namespace Scaleform
{
    class MemoryHeap;

    // Growable text buffer on a memory heap.
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap);
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        size_t GetSize() const { return Size; }

        char* pData;            // 0x00
        size_t Size;            // 0x08
        size_t BufferSize;      // 0x10
        size_t GrowSize;        // 0x18
        bool LengthIsSize;      // 0x20
        MemoryHeap* pHeap;      // 0x28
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

            const char* pData;           // 0x00
            ASStringManager* pManager;   // 0x08
            ASStringNode* pNextAlloc;    // 0x10
            uint32_t RefCount;           // 0x18
        };

        class ASConstString
        {
        protected:
            ASStringNode* pNode;   // 0x00
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode)
            {
                pNode = pnode;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, size_t length);

            ASString CreateString(const char* pstr, size_t length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            class StringManagerOwner
            {
            public:
                // The movie's string manager, at +0x208.
                ASStringManager& GetStringManager() { return **reinterpret_cast<ASStringManager**>(reinterpret_cast<uint8_t*>(this) + 0x208); }
            };

            class VM
            {
            public:
                ASStringManager& GetStringManager() const { return pStringOwner->GetStringManager(); }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                void* unk00;                        // 0x00
                void* unk08;                        // 0x08
                StringManagerOwner* pStringOwner;   // 0x10
                void* unk18;                        // 0x18
                void* unk20;                        // 0x20
                void* unk28;                        // 0x28
                MemoryHeap* MHeap;                  // 0x30
            };

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00;   // 0x00
                void* unk08;   // 0x08
                void* unk10;   // 0x10
                void* unk18;   // 0x18
                void* unk20;   // 0x20
                void* unk28;   // 0x28
                void* unk30;   // 0x30
                void* unk38;   // 0x38
                void* unk40;   // 0x40
                void* unk48;   // 0x48
                void* unk50;   // 0x50
                void* unk58;   // 0x58
                void* unk60;   // 0x60
                void* unk68;   // 0x68
                void* unk70;   // 0x70
                void* unk78;   // 0x78
                VM* pVM;         // 0x80
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08;       // 0x08
                        void* unk10;       // 0x10
                        void* unk18;       // 0x18
                        void* unk20;       // 0x20
                        Traits* pTraits;   // 0x28
                        void* unk30;       // 0x30
                        void* unk38;       // 0x38
                    };

                    class XML : public Object
                    {
                    public:
                        virtual void Slot01();
                        virtual void Slot02();
                        virtual void Slot03();
                        virtual void Slot04();
                        virtual void Slot05();
                        virtual void Slot06();
                        virtual void Slot07();
                        virtual void Slot08();
                        virtual void Slot09();
                        virtual void Slot10();
                        virtual void Slot11();
                        virtual void Slot12();
                        virtual void Slot13();
                        virtual void Slot14();
                        virtual void Slot15();
                        virtual void Slot16();
                        virtual void Slot17();
                        virtual void Slot18();
                        virtual void Slot19();
                        virtual void Slot20();
                        virtual void Slot21();
                        virtual void Slot22();
                        virtual void Slot23();
                        virtual void Slot24();
                        virtual void ToXMLString(StringBuffer& buf, int ident, const void* ns, const void* parentNs);

                        void AS3toXMLString(ASString& result);

                        ASString Text;      // 0x40
                        void* Parent;       // 0x48
                    };

                    // Serialises this node into an XML string.
                    // src: PC_PDB_2019 0x14217ee30
                    void XML::AS3toXMLString(ASString& result)
                    {
                        VM& vm = GetVM();
                        StringBuffer buf(vm.GetMemoryHeap());
                        ToXMLString(buf, 0, 0, 0);
                        result = vm.GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217ee30
