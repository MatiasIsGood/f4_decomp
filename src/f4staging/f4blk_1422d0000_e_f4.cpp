// src/f4staging/f4blk_1422d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422de320
namespace f4m_1422de320 {
// src: PC_PDB_2019 0x1422de320
// Scaleform::GFx::FontManager::FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate)
// (Scaleform/GFx/GFx_FontManager.cpp)

extern const void* const DAT_142ee7c48[];   // Scaleform::GFx::FontManager vtable

namespace Scaleform {

    // src: RTTI (vtable ??_7RefCountImplCore@Scaleform@@6B@)
    class RefCountImplCore {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: PC_PDB_2019
    class String {
    public:
        String();

        void* pData;   // 00
    };

    template <class C>
    class Ptr {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    namespace Render {
        namespace Text {
            // src: PC_PDB_2019 (FontManagerBase : RefCountBase<FontManagerBase, Stat>)
            class __declspec(novtable) FontManagerBase : public RefCountImplCore {
            public:
                FontManagerBase(const void* const* apVtable)
                {
                    *reinterpret_cast<const void* const**>(this) = apVtable;
                }
            };
        }
    }

    namespace GFx {
        class MovieImpl;
        class MovieDefImpl;
        class FontManagerStates;
        class ResourceWeakLib;
        class FontHandle;
        class MovieDataDef;

        namespace FontMap {
            // src: PC_PDB_2019
            struct MapEntry {
                MapEntry() : ScaleFactor(1.0f), Flags(0x10) {}

                String Name;          // 00
                float ScaleFactor;    // 08
                unsigned int Flags;   // 0c
            };
        }

        // src: PC_PDB_2019
        class __declspec(novtable) FontManager : public Render::Text::FontManagerBase {
        public:
            FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate);

        private:
            void commonInit();

            struct CreatedFontsSet {
                CreatedFontsSet() : pTable(0) {}
                void* pTable;
            };
            struct FontMoviesArray {
                FontMoviesArray() : Data(0), Size(0), Capacity(0) {}
                Ptr<MovieDataDef>* Data;
                unsigned __int64 Size;
                unsigned __int64 Capacity;
            };

            CreatedFontsSet CreatedFonts;       // 10
            FontMoviesArray FontMovies;         // 18
            MovieDefImpl* pDefImpl;             // 30
            ResourceWeakLib* pWeakLib;          // 38
            FontManagerStates* pState;          // 40
            Ptr<FontHandle> pEmptyFont;         // 48
            FontMap::MapEntry FontMapEntry;     // 50
            MovieImpl* pMovie;                  // 60
            Ptr<FontHandle> pIMECandidateFont;  // 68
        };

        FontManager::FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate)
            : Render::Text::FontManagerBase(DAT_142ee7c48)
        {
            pMovie = movie;
            pDefImpl = pdefImpl;
            pWeakLib = 0;
            pState = pstate;
            commonInit();
        }
    }
}
}   // namespace f4m_1422de320
