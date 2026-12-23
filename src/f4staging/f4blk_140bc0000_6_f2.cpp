// src/f4staging/f4blk_140bc0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140bc6090
namespace f4m_140bc6090 {
// StreamingInstallMenu::UpdateVideoPlaylist (src: PC_PDB_2019 0x140bc6090): shows the background unless a movie
// is playing in the background and the delay has run, counts the delay down, and when it expires advances through
// the random video playlist, builds the localized file suffix, and either preloads the next movie on the loading
// thread or plays it as the background and hides the background element. Stand-in definitions for the types the
// shared headers do not yet fully provide; names and layouts from the Fallout 4 1.10.155 PDB (src: PDB 1.10.155)
// and the shared symbol map.

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: layout, ValueType, ValueUnion, GetType and Invoke)
        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Null = 0x01,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Number = 0x05,
                VT_String = 0x06,
                VT_StringW = 0x07,
                VT_Object = 0x08,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a,
                VT_Closure = 0x0b,
                VT_ConvertBoolean = 0x82,
                VT_ConvertInt = 0x83,
                VT_ConvertUInt = 0x84,
                VT_ConvertNumber = 0x85,
                VT_ConvertString = 0x86,
                VT_ConvertStringW = 0x87,

                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, uint64_t nargs, bool isdobj);   // src: PDB 1.10.155 (method name, prototype)
                void ObjectRelease(Value* val, void* pobj);   // src: PDB 1.10.155 (method name, prototype)
            };

            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsUndefined() const { return GetType() == VT_Undefined; }
            bool IsNull() const { return GetType() == VT_Null; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            bool Invoke(const char* name, Value* presult, const Value* pargs, uint64_t nargs)
            {
                return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
            }

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;
        };
    }
}

// src: PDB 1.10.155 (class): the string's memory policy base, empty at offset 0
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template, layout, methods Set / operator+= / QString)
template <class CharType, int MaxLength, class MemoryManagementPol>
class BSStringT : private MemoryManagementPol
{
public:
    bool Set(const char* text, uint64_t length);
    BSStringT& operator+=(const char* text);

    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};


// src: PDB 1.10.155 (array member type and index access; the shared header's allocator buffer at 0 and size at 0x10)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return reinterpret_cast<T*>(this->data)[index]; }

    // BSTArrayBase's QSize in the PDB, which the shared header does not declare
    uint32_t QSize() const { return this->size; }
};

// src: PDB 1.10.155 (class, enumeration, member at 0x30, method QPlayingBackground)
class Movie
{
public:
    enum PLAYING_STATE
    {
        MOVIE_NOT_PLAYING = 0,
        MOVIE_PLAYING = 1,
        MOVIE_PLAYING_BACKGROUND = 2
    };

    bool QPlayingBackground() { return ePlayingState == MOVIE_PLAYING_BACKGROUND; }

    uint8_t unknown000[0x30];
    PLAYING_STATE ePlayingState;
    uint8_t unknown034[0x4];

    // src: PDB 1.10.155 (nested struct, layout, static Create)
    struct PlaybackSettings
    {
        static PlaybackSettings FUN_142483730(const char* apFilename, uint8_t aOptions, const char* apSuffix, uint32_t aPreferredAudioTrack);   // the static Create factory

        uint32_t PreferredAudioTrack;
        uint32_t unknown004;
        const char* pFilename;
        const char* pSuffix;
        uint8_t Options;
        uint8_t unknown019[0x7];
    };
};

// src: PDB 1.10.155 (class, member at 0x18, methods GetPlayingBackground, PlayBackground, ThreadLoadMovieWithSettings)
class MoviePlayer
{
public:
    bool GetPlayingBackground()
    {
        return pCurrentMovie ? pCurrentMovie->QPlayingBackground() : false;
    }
    bool PlayBackground(const Movie::PlaybackSettings& settings);
    void ThreadLoadMovieWithSettings(const Movie::PlaybackSettings* settings, void (*callback)(void));

    uint8_t unknown000[0x18];
    Movie* pCurrentMovie;
    uint8_t unknown020[0x38];
};

extern const char* const DAT_1430a2050[];   // the language strings array, the static LanguageStringsA array of BSSysInfoSystemUtility by its PDB name

// src: PDB 1.10.155 (class, enumeration, static QInstance, GetLanguage, GetEFIGSLanguage, QSystemInfoUtility's target)
class BSSysInfoSystemUtility
{
public:
    enum LANGUAGE
    {
        LANGUAGE_NONE = 0,
        LANGUAGE_ENGLISH = 1,
        LANGUAGE_FRENCH = 2,
        LANGUAGE_ITALIAN = 3,
        LANGUAGE_GERMAN = 4,
        LANGUAGE_SPANISH = 5,
        LANGUAGE_MEXICAN_SPANISH = 6,
        LANGUAGE_POLISH = 7,
        LANGUAGE_JAPANESE = 8,
        LANGUAGE_DUTCH = 9,
        LANGUAGE_PORTUGUESE = 10,
        LANGUAGE_BRAZILIAN_PORTUGUESE = 11,
        LANGUAGE_RUSSIAN = 12,
        LANGUAGE_KOREAN = 13,
        LANGUAGE_CHINESE_TRADITIONAL = 14,
        LANGUAGE_CHINESE_SIMPLIFIED = 15,
        LANGUAGE_FINNISH = 0x10,
        LANGUAGE_SWEDISH = 0x11,
        LANGUAGE_DANISH = 0x12,
        LANGUAGE_NORWEGIAN = 0x13,
        LANGUAGE_UNKNOWN = 0x14,
        MAX_LANGUAGES = 0x15
    };

    static BSSysInfoSystemUtility& QInstance();
    static LANGUAGE GetLanguage(const char* const text);
    static LANGUAGE GetEFIGSLanguage(LANGUAGE language);

    const char* const* QLanguageStrings() { return DAT_1430a2050; }
};

// src: PDB 1.10.155 (class, static QInstance, QSystemInfoUtility)
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();

    BSSysInfoSystemUtility& QSystemInfoUtility() { return BSSysInfoSystemUtility::QInstance(); }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PDB 1.10.155 (class layout, members and statics used here)
class StreamingInstallMenu
{
public:
    static void OnThreadVideoLoaded();

private:
    void InitializeMovieSources();
    void UpdateVideoPlaylist(float afTimeDelta);   // src: PC_PDB_2019 0x140bc6090

    uint8_t unknown000[0x20];
    Scaleform::GFx::Value MenuObj;
    uint8_t unknown040[0xd8];
    uint16_t MoviePlayIndex;
    uint16_t unknown11a;
    float MovieDelayTimer;
    bool PostIntallationInitialized;
    bool ReadyToStartGame;
    uint16_t unknown122;
    float MovieDelayTimerConfig;
    BSTArray<BSString, BSTArrayHeapAllocator> RandomMoviePlaylistA;
};

extern MoviePlayer* DAT_146593be8;   // the movie player singleton pointer
extern bool DAT_145a68bd0;   // MovieIsPreLoading, the static member by its PDB name
extern BSString DAT_145a68c08;   // VideoToPlay, the static member by its PDB name
extern BSString DAT_145a68c18;   // VideoToPlaySuffixToTry, the static member by its PDB name
extern Movie::PlaybackSettings DAT_145a68bd8;   // VideoToPlaySettings, the static member by its PDB name
extern bool DAT_1437828a8;   // the preload-on-thread flag read here
extern const char* DAT_1436d4b40;   // the language name string passed to GetLanguage
extern const char DAT_142c5cf1c[];   // the suffix prefix string

void StreamingInstallMenu::UpdateVideoPlaylist(float afTimeDelta)
{
    if (!DAT_146593be8->GetPlayingBackground())
    {
        if (MovieDelayTimer >= MovieDelayTimerConfig)
            MenuObj.Invoke("ShowBackground", 0, 0, 0);
    }

    if (!DAT_146593be8->GetPlayingBackground() && MovieDelayTimer > 0.0f)
        MovieDelayTimer -= afTimeDelta;

    if (!DAT_146593be8->GetPlayingBackground() && MovieDelayTimer <= 0.0f && !DAT_145a68bd0)
    {
        MovieDelayTimer = MovieDelayTimerConfig;
        ++MoviePlayIndex;
        if (MoviePlayIndex >= RandomMoviePlaylistA.QSize())
        {
            InitializeMovieSources();
            MoviePlayIndex = 0;
        }

        DAT_145a68c08.Set(RandomMoviePlaylistA[MoviePlayIndex].QString(), 0);

        BSSysInfoSystemUtility::LANGUAGE language =
            BSSystemUtility::QInstance().QSystemInfoUtility().GetLanguage(DAT_1436d4b40);
        DAT_145a68c18.Set(DAT_142c5cf1c, 0);
        DAT_145a68c18 += BSSystemUtility::QInstance().QSystemInfoUtility().QLanguageStrings()[language];

        if (DAT_1437828a8)
        {
            DAT_145a68bd0 = true;
            DAT_145a68bd8 = Movie::PlaybackSettings::FUN_142483730(
                DAT_145a68c08.QString(),
                0x30,
                DAT_145a68c18.QString(),
                BSSystemUtility::QInstance().QSystemInfoUtility().GetEFIGSLanguage(language));
            DAT_146593be8->ThreadLoadMovieWithSettings(&DAT_145a68bd8, &StreamingInstallMenu::OnThreadVideoLoaded);
        }
        else
        {
            Movie::PlaybackSettings settings;
            settings = Movie::PlaybackSettings::FUN_142483730(
                DAT_145a68c08.QString(),
                0x30,
                DAT_145a68c18.QString(),
                BSSystemUtility::QInstance().QSystemInfoUtility().GetEFIGSLanguage(language));
            settings.Options |= 4;
            DAT_146593be8->PlayBackground(settings);
            MenuObj.Invoke("HideBackground", 0, 0, 0);
        }
    }
}
}   // namespace f4m_140bc6090
