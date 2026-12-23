// src/f4staging/f4blk_1413c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413c9690
namespace f4m_1413c9690 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& a_rhs);
    BSStringPool::Entry* pData;
};

namespace BSScript
{
    // A script virtual machine. Objects that keep one hold its reference count.
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long lRefCount;
    };

    // Base of the value a delayed functor hands back to the script.
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() {}
        virtual ~ICachedErrorMessage();
        virtual void GetError(class Variable& a_error) = 0;
    };
}

namespace GameScript
{
    // A functor the game thread runs later; a smart pointer keeps it alive until then.
    class DelayFunctor : public BSScript::ICachedErrorMessage
    {
    public:
        DelayFunctor(unsigned int auiStackID) : m_refCount(auiStackID) {}

        virtual ~DelayFunctor();
        virtual void Run() = 0;
        virtual bool IsLatent() const = 0;
        virtual bool NeedsSave() const { return false; }
        virtual bool Save(class BSStorage& a_storage) const = 0;
        virtual bool Load(const class BSStorage& a_storage, unsigned int a_version, bool& a_done) = 0;
        virtual unsigned int GetFunctorTypeID() const = 0;

    protected:
        struct RefCount
        {
            unsigned int uiCount;
            unsigned int uiStackID;

            RefCount(unsigned int auiStackID) : uiCount(0), uiStackID(auiStackID) {}
        };

        RefCount m_refCount;
    };

    namespace
    {
        // What the functor needs to know about the movie it plays.
        struct MovieData
        {
            BSFixedString sFileName;
            unsigned int uiFlags;
            unsigned int uiUninitialized;
            bool bStarted;
            BSScript::IVirtualMachine* pVM;

            MovieData(const BSFixedString& a_filename, BSScript::IVirtualMachine* apVM)
                : sFileName(), uiFlags(0), bStarted(false), pVM(apVM)
            {
                if (pVM)
                    _InterlockedIncrement(&pVM->lRefCount);
                sFileName = a_filename;
            }

            void SetOptions(bool abInterruptible, bool abLetterBoxed, bool abAudioMuted, bool abMusicMuted, bool abIsNewGameBink)
            {
                if (abInterruptible)
                    uiFlags |= 1;
                else
                    uiFlags &= ~1u;
                if (abLetterBoxed)
                    uiFlags |= 2;
                else
                    uiFlags &= ~2u;
                if (abAudioMuted)
                    uiFlags |= 4;
                else
                    uiFlags &= ~4u;
                if (abMusicMuted)
                    uiFlags |= 8;
                else
                    uiFlags &= ~8u;
                if (abIsNewGameBink)
                    uiFlags |= 0x10;
                else
                    uiFlags &= ~0x10u;
            }
        };

        class PlayBinkFunctor : public DelayFunctor
        {
        public:
            PlayBinkFunctor(const BSFixedString& arFilenameC, bool abInterruptible, bool abAudioMuted, bool abMusicMuted,
                bool abLetterBoxed, bool abIsNewGameBink, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);

            void Run() override;

        private:
            MovieData m_data;
        };
    }
}

// src: PC_PDB_2019 0x1413c9690
GameScript::PlayBinkFunctor::PlayBinkFunctor(const BSFixedString& arFilenameC, bool abInterruptible, bool abAudioMuted,
    bool abMusicMuted, bool abLetterBoxed, bool abIsNewGameBink, BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
: DelayFunctor(auiStackID), m_data(arFilenameC, apVM)
{
    m_data.SetOptions(abInterruptible, abLetterBoxed, abAudioMuted, abMusicMuted, abIsNewGameBink);
}
}   // namespace f4m_1413c9690

// @f4 0x1413c9780
namespace f4m_1413c9780 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSScript
{
    // Base of the cached error messages a delayed functor can report.
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() {}
        virtual ~ICachedErrorMessage();
        virtual const char* GetError() const = 0;
    };
}

namespace GameScript
{
    // A functor that the game thread runs after a delay; it is kept alive by a smart pointer.
    class DelayFunctor : public BSScript::ICachedErrorMessage
    {
    public:
        DelayFunctor() : m_refCount() {}

        virtual ~DelayFunctor();
        virtual void Run() = 0;
        virtual bool IsLatent() const = 0;
        virtual bool NeedsSave() const { return false; }
        virtual bool Save(class BSStorage& a_storage) const = 0;
        virtual bool Load(const class BSStorage& a_storage, unsigned int a_uiVersion, bool& a_abDone) = 0;
        virtual bool EditsSavedGames() const = 0;

    protected:
        struct RefCount
        {
            unsigned int uiCount;
            unsigned int uiFlags;

            RefCount() : uiCount(0), uiFlags(0) {}
        };

        RefCount m_refCount;
    };

    namespace
    {
        // What the functor needs to know about the movie it has to play.
        struct BinkMovie
        {
            BSFixedString sFileName;
            unsigned int uiFlags;
            float fStartTime;
            void* pCallback;
            void* pScreen;

            BinkMovie() : uiFlags(0), pScreen(0) {}
        };

        class PlayBinkFunctor : public DelayFunctor
        {
        public:
            PlayBinkFunctor();

            void Run() override;

        private:
            BinkMovie m_movie;
        };
    }
}

// src: PC_PDB_2019 0x1413c9780
GameScript::PlayBinkFunctor::PlayBinkFunctor()
{
}
}   // namespace f4m_1413c9780
