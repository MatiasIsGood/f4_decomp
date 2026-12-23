// BSScript_ICachedErrorMessage.h: BSScript::ICachedErrorMessage (bsscript, class, 0x8) and
// BSScript::Internal::CachedErrorMessageImpl<const char*> (class, 0x18)
// Header wave, 10 Dec 2026 (requested by contributor #900310 and xwcg): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layouts equal the PDB's (vfptr at 0, size 8; Message at 8, sCachedValue at 0x10, size 0x18).
// Tables: ??_7ICachedErrorMessage@BSScript@@6B@ (0x14307b6f0) is the destructor and the pure GetErrorMsg; the
// CachedErrorMessageImpl<const char*> table (0x142d8dce0) overrides both.
// ICachedErrorMessage's constructor (0x14270a120) and destructor (0x14270a140) are out of line, as in the game.
// CachedErrorMessageImpl<const char*>: the constructor is inline, the body of the verified 0x14140c030 (the game also keeps a
// copy, 0x1412c7a90: the base constructor call, Message, then BSFixedString()), so it needs BSFixedString's constructor and
// destructor: #define BSFIXEDSTRING_SPECIAL_MEMBERS before the first #include. Without that macro only ICachedErrorMessage is
// declared. GetErrorMsg is out of line (0x1412c7fb0). Other instantiations (char*, std::function) are not declared yet.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

namespace BSScript
{
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();   // 0x14270a120
        virtual ~ICachedErrorMessage();   // slot 0; 0x14270a140 (scalar deleting destructor 0x14270c600)
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;   // slot 1
    };

    namespace Internal
    {
        template<class T> class CachedErrorMessageImpl;

#if defined(BSFIXEDSTRING_SPECIAL_MEMBERS)
        template<> class CachedErrorMessageImpl<const char*> : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const char* apMessage) : Message(apMessage) {}   // inline (kept copy 0x1412c7a90)
            virtual void GetErrorMsg(BSFixedString& arMessage) const;   // slot 1, 0x1412c7fb0

            const char* Message;   // 0x8
            BSFixedString sCachedValue;   // 0x10
        };
#if defined(CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS)
        // 15 Dec 2026 (RedWatchWanderer, kit 2026-12-15.2): opt-in CachedErrorMessageImpl<char*> (RTTI
        // .?AV?$CachedErrorMessageImpl@PEAD@Internal@BSScript@@, vtable 0x142d8dfc8), the same layout as <const char*>.
        // The constructor compiles to 0x1412cf730 (58 B), the destructor to 0x1412d0220 (31 B) and the scalar deleting
        // destructor to 0x1412d1140 (97 B, with the engine's global operator delete). Off by default: some solved units
        // carry a private copy of this class.
        template<> class CachedErrorMessageImpl<char*> : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(char* apMessage) : Message(apMessage) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const;   // slot 1

            char* Message;   // 0x8
            BSFixedString sCachedValue;   // 0x10
        };
#endif
#endif
    }
}
