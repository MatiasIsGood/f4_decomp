// src/f4staging/f4blk_142290000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142294660
namespace f4m_142294660 {
namespace Scaleform
{
	namespace GFx
	{
		struct ASStringNode
		{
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

		class ASString
		{
		public:
			explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
			ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		class ASStringManager
		{
		public:
			ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
			uint8_t unk00[0x40];
			ASStringNode EmptyStringNode;  // 40
		};

		class InteractiveObject
		{
		public:
			ASStringManager* GetStringManager() const;
		};

		class TextField : public InteractiveObject
		{
		public:
			struct ShadowParams
			{
				uint64_t unk00;
				ASString ShadowStyleStr;  // 08
			};
			ASString GetShadowStyle() const;
			uint8_t unk00[0x118];
			ShadowParams* pShadow;  // 118
		};

		// src: PC_PDB_2019 0x142294660
		ASString TextField::GetShadowStyle() const
		{
			return pShadow ? pShadow->ShadowStyleStr : GetStringManager()->CreateEmptyString();
		}
	}
}
}   // namespace f4m_142294660
