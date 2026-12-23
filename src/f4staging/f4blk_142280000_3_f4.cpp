// src/f4staging/f4blk_142280000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142283580
namespace f4m_142283580 {
// src: PC_PDB_2019 0x142283580 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (struct template NewOverrideBase: the class operator delete frees through the global heap)
    template <int StatId>
    struct NewOverrideBase
    {
        static void operator delete(void* p) { DAT_146577eb0->unknown060(p); }
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; the assignment from a reference takes no new reference)
    // The library declares its Ptr members forced inline (its inline macro); the assignment is written with the plain MSVC keyword here.
    template <class T>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(const T& src)
        {
            if (pObject)
                pObject->Release();
            pObject = const_cast<T*>(&src);
            return *this;
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            // src: PDB 1.10.155 (class Allocator: AllocateTextFormat stays in the library)
            class Allocator
            {
            public:
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);
            };

            // src: PDB 1.10.155 (class TextFormat: size 0x50; the allocator and the reference count lead, the rest is a gap named by offset)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();
                TextFormat Merge(const TextFormat& fmt) const;

                void Release() { if (--RefCount == 0) delete this; }

                Allocator* pAllocator;
                unsigned RefCount;
                size_t unknown010;
                size_t unknown018;
                size_t unknown020;
                size_t unknown028;
                size_t unknown030;
                size_t unknown038;
                size_t unknown040;
                size_t unknown048;
            };

            // src: PDB 1.10.155 (class CompositionStringBase: the slots used here carry the library's names, the destructor leads)
            class CompositionStringBase
            {
            public:
                virtual ~CompositionStringBase();
                virtual size_t GetPosition() const = 0;
                virtual size_t GetLength() const = 0;
                virtual const wchar_t* GetText() const = 0;
                virtual TextFormat* GetTextFormat(size_t pos) = 0;
                virtual Allocator* GetAllocator() const = 0;

                unsigned RefCount;
            };

            class Paragraph
            {
            public:
                // src: PDB 1.10.155 (struct CharacterInfo: size 0x18; the copy assignment stays in the library)
                struct CharacterInfo
                {
                    CharacterInfo& operator=(const CharacterInfo& src);

                    Ptr<TextFormat> pFormat;
                    size_t Index;
                    wchar_t Character;
                };

                // src: PDB 1.10.155 (class CharactersIterator: size 0x40, only the dereference is used)
                class CharactersIterator
                {
                public:
                    CharacterInfo& operator*();
                    CharacterInfo* operator->() { return &(**this); }

                    unsigned char unknown000[0x40];
                };

                size_t GetStartIndex() const { return StartIndex; }

                unsigned char unknown000[0x38];
                size_t StartIndex;
            };

            // src: PDB 1.10.155 (class RightToLeftIterator: size 0x48, only the dereference is used)
            class RightToLeftIterator
            {
            public:
                Paragraph::CharacterInfo& operator*();

                unsigned char unknown000[0x48];
            };

            // src: PDB 1.10.155 (class DocView: only the flag byte at +0x148)
            class DocView
            {
            public:
                enum DocFlags
                {
                    Flags_PasswordMode = 0x10
                };

                bool IsPasswordMode() const { return (Flags & Flags_PasswordMode) != 0; }

                unsigned char unknown000[0x148];
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class GFxLineCursor: size 0x160, the members used here; the gaps are named by offset)
            class GFxLineCursor
            {
            public:
                bool IsRightToLeft() const { return RightToLeft; }

                const Paragraph::CharacterInfo& operator*();

                unsigned char unknown000[0x28];
                Ptr<CompositionStringBase> pComposStr;      // +0x28
                unsigned char unknown030[0x10];
                size_t ComposStrCurPos;                     // +0x40
                DocView* pDocView;                          // +0x48
                const Paragraph* pParagraph;                // +0x50
                unsigned char unknown058[0x18];
                Paragraph::CharactersIterator CharIter;     // +0x70
                Paragraph::CharacterInfo CharInfoHolder;    // +0xb0
                unsigned char unknown0c8[0x40];
                RightToLeftIterator RLCharIter;             // +0x108
                bool RightToLeft;                           // +0x150
            };

            const Paragraph::CharacterInfo& GFxLineCursor::operator*()
            {
                CharInfoHolder.Index = CharIter->Index;
                if (pComposStr && pComposStr->GetLength() > 0)
                {
                    size_t curTextPos = CharInfoHolder.Index + pParagraph->GetStartIndex();
                    if (curTextPos >= pComposStr->GetPosition())
                    {
                        if (curTextPos == pComposStr->GetPosition() && ComposStrCurPos < pComposStr->GetLength())
                        {
                            CharInfoHolder.Index = CharIter->Index + ComposStrCurPos;
                            CharInfoHolder.Character = pComposStr->GetText()[ComposStrCurPos];
                            CharInfoHolder.pFormat = *pComposStr->GetAllocator()->AllocateTextFormat(
                                CharIter->pFormat->Merge(*pComposStr->GetTextFormat(ComposStrCurPos)));
                            return CharInfoHolder;
                        }
                        else
                        {
                            CharInfoHolder.Index = CharIter->Index + pComposStr->GetLength();
                        }
                    }
                }

                if (!IsRightToLeft())
                {
                    CharInfoHolder = *CharIter;
                    if (pDocView->IsPasswordMode() && CharInfoHolder.Character != '\0')
                        CharInfoHolder.Character = '*';
                }
                else
                {
                    CharInfoHolder = *RLCharIter;
                    if (pDocView->IsPasswordMode() && CharInfoHolder.Character != '\0')
                        CharInfoHolder.Character = '*';
                }

                return CharInfoHolder;
            }
        }
    }
}
}   // namespace f4m_142283580
