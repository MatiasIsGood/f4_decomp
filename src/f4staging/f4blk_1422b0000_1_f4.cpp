// src/f4staging/f4blk_1422b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b1ec0
namespace f4m_1422b1ec0 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Pop_1422b1ec0(long& result);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Pop_1422b1ec0(long& result) {
    if (!CheckFixed()) {
        return;
    }
    if (static_cast<uint32_t>(V.Size) > 0) {
        long val = V.Data[V.Size - 1];
        V.Resize(V.Size - 1);
        result = val;
    }
}
}   // namespace f4m_1422b1ec0

// @f4 0x1422b1f50
namespace f4m_1422b1f50 {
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
				enum ErrorID { eVectorFixedError = 1126 };

				class Error
				{
				public:
					Error(ErrorID id, VM& vm);
					ErrorID ID;
					ASString Message;
				};

				void ThrowSecurityError(const Error& e);
			};

			template <class T>
			class VectorBase
			{
			public:
				bool CheckFixed() const
				{
					if (Fixed)
						GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
					return !Fixed;
				}
				VM& GetVM() const { return *pVM; }
				uint32_t GetSize() const { return static_cast<uint32_t>(V.Size); }

				template <class U> void Pop(U& result);

				uint64_t unk00;  // 00
				bool Fixed;      // 08
				VM* pVM;         // 10
				ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;  // 18
			};

			// src: PC_PDB_2019 0x1422b1f50
			template <>
			template <>
			void VectorBase<unsigned long>::Pop<unsigned long>(unsigned long& result)
			{
				if (CheckFixed() && GetSize() > 0) {
					const unsigned long back = V.Data[V.Size - 1];
					V.Resize(V.Size - 1);
					result = back;
				}
			}
		}
	}
}
}   // namespace f4m_1422b1f50
