// src/f4staging/f4blk_142400000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142405d30
namespace f4m_142405d30 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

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

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        class MovieImpl
        {
        public:
            enum MultitouchInputMode
            {
                MTI_None = 0,
                MTI_TouchPoint = 1,
                MTI_Gesture = 2,
                MTI_Mixed = 3
            };

            MultitouchInputMode GetMultitouchInputMode() const;
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            // stand-in: the AS3 movie root keeps the movie at 0x10
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[87];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_ui
                {
                    class Multitouch : public Class
                    {
                    public:
                        void inputModeGet(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142405d30
                    void Multitouch::inputModeGet(ASString& result)
                    {
                        VM& vm = GetVM();
                        switch (vm.GetMovieRoot()->GetMovieImpl()->GetMultitouchInputMode())
                        {
                        case MovieImpl::MTI_TouchPoint:
                            result = vm.GetStringManager().CreateConstString("touchPoint");
                            break;
                        case MovieImpl::MTI_Gesture:
                            result = vm.GetStringManager().CreateConstString("gesture");
                            break;
                        case MovieImpl::MTI_Mixed:
                            result = vm.GetStringManager().CreateConstString("mixed");
                            break;
                        default:
                            result = vm.GetStringManager().CreateConstString("none");
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142405d30
