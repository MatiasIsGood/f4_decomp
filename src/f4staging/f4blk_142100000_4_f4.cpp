// src/f4staging/f4blk_142100000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142104720
namespace f4m_142104720 {
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    namespace GFx
    {
        class MovieImpl;

        // Owning pointer to a reference-counted object.
        template <class T>
        class Ptr
        {
        public:
            Ptr(T* apObject) : pObject(apObject) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }
            T* operator->() const { return pObject; }
            operator T*() const { return pObject; }

            T* pObject;
        };

        class KeyboardState
        {
        public:
            void ResetState();

            uint8_t aData[0x10];
        };

        class MouseState
        {
        public:
            void ResetState();

            uint8_t aData[0x50];
        };

        // A movie state object that is told when the movie gains or loses focus.
        class FocusHandlerState : public RefCountVImpl
        {
        public:
            virtual void Reserved01();
            virtual void Reserved02();
            virtual void Reserved03();
            virtual void Reserved04();
            virtual void Reserved05();
            virtual void Reserved06();
            virtual void Reserved07();
            virtual void Reserved08();
            virtual void Reserved09();
            virtual void Reserved10();
            virtual void Reserved11();
            virtual void Reserved12();
            virtual void Reserved13();
            virtual void Reserved14();
            virtual void Reserved15();
            virtual void Reserved16();
            virtual void Reserved17();
            virtual void Reserved18();
            virtual void Reserved19();
            virtual void Reserved20();
            virtual void Reserved21();
            virtual void Reserved22();
            virtual void Reserved23();
            virtual void Reserved24();
            virtual void Reserved25();
            virtual void Reserved26();
            virtual void Reserved27();
            virtual void Reserved28();
            virtual void SetFocusMovie(MovieImpl* apMovie);
        };

        // Hands out the movie's state objects by type.
        class StateBag
        {
        public:
            virtual void Reserved00();
            virtual void Reserved01();
            virtual void Reserved02();
            virtual FocusHandlerState* GetStateAddRef(int aeStateType);
        };

        // The object that is told about the focus change.
        class FocusOwner
        {
        public:
            virtual void Reserved00();
            virtual void Reserved01();
            virtual void Reserved02();
            virtual void Reserved03();
            virtual void Reserved04();
            virtual void Reserved05();
            virtual void Reserved06();
            virtual void Reserved07();
            virtual void Reserved08();
            virtual void Reserved09();
            virtual void Reserved10();
            virtual void Reserved11();
            virtual void Reserved12();
            virtual void Reserved13();
            virtual void Reserved14();
            virtual void Reserved15();
            virtual void Reserved16();
            virtual void Reserved17();
            virtual void Reserved18();
            virtual void Reserved19();
            virtual void Reserved20();
            virtual void Reserved21();
            virtual void Reserved22();
            virtual void Reserved23();
            virtual void Reserved24();
            virtual void Reserved25();
            virtual void Reserved26();
            virtual void OnMovieFocus(bool abSet);
        };

        // A word of movie flags that can be set or cleared by mask.
        struct MovieFlags
        {
            uint32_t uiValue;

            void SetFlag(uint32_t auiMask, bool abSet)
            {
                if (abSet)
                    uiValue |= auiMask;
                else
                    uiValue &= ~auiMask;
            }
        };

        class MovieRefBase
        {
        public:
            virtual ~MovieRefBase();

            int iRefCount;
        };

        class MovieImpl : public MovieRefBase, public StateBag
        {
        public:
            void OnMovieFocus(bool set);

            FocusOwner* pFocusOwner;
            uint8_t aPad20[0x21B0];
            MouseState kMouseState;
            uint8_t aPad2220[0x10];
            KeyboardState kKeyboardState;
            uint8_t aPad2240[0xD40];
            MovieFlags kFlags;
        };

        // src: PC_PDB_2019 0x142104720
        void MovieImpl::OnMovieFocus(bool set)
        {
            if (!set)
            {
                kKeyboardState.ResetState();
                kMouseState.ResetState();
            }

            kFlags.SetFlag(0x40000, set);

            Ptr<FocusHandlerState> pHandler = GetStateAddRef(0x1B);
            if (pHandler)
                pHandler->SetFocusMovie(set ? this : 0);

            pFocusOwner->OnMovieFocus(set);

        }
    }
}
}   // namespace f4m_142104720
