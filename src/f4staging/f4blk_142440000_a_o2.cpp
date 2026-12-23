// src/f4staging/f4blk_142440000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14244ae40
namespace f4m_14244ae40 {
// big2_predefinedEntityName  // src: expat 2.1.0 xmltok.cpp, expat_2.1.0 version string in the executable ("expat_2.1.0" version string in the executable)


extern "C" {














typedef char XML_Char;
typedef char XML_LChar;










typedef long XML_Index;
typedef unsigned long XML_Size;


}

extern "C" {


































































































typedef struct position {
  
  XML_Size lineNumber;
  XML_Size columnNumber;
} POSITION;

typedef struct {
  const char *name;
  const char *valuePtr;
  const char *valueEnd;
  char normalized;
} ATTRIBUTE;

struct encoding;
typedef struct encoding ENCODING;

typedef int ( *SCANNER)(const ENCODING *,
                               const char *,
                               const char *,
                               const char **);

struct encoding {
  SCANNER scanners[4];
  SCANNER literalScanners[2];
  int ( *sameName)(const ENCODING *,
                          const char *,
                          const char *);
  int ( *nameMatchesAscii)(const ENCODING *,
                                  const char *,
                                  const char *,
                                  const char *);
  int ( *nameLength)(const ENCODING *, const char *);
  const char *( *skipS)(const ENCODING *, const char *);
  int ( *getAtts)(const ENCODING *enc,
                         const char *ptr,
                         int attsMax,
                         ATTRIBUTE *atts);
  int ( *charRefNumber)(const ENCODING *enc, const char *ptr);
  int ( *predefinedEntityName)(const ENCODING *,
                                      const char *,
                                      const char *);
  void ( *updatePosition)(const ENCODING *,
                                 const char *ptr,
                                 const char *end,
                                 POSITION *);
  int ( *isPublicId)(const ENCODING *enc,
                            const char *ptr,
                            const char *end,
                            const char **badPtr);
  void ( *utf8Convert)(const ENCODING *enc,
                              const char **fromP,
                              const char *fromLim,
                              char **toP,
                              const char *toLim);
  void ( *utf16Convert)(const ENCODING *enc,
                               const char **fromP,
                               const char *fromLim,
                               unsigned short **toP,
                               const unsigned short *toLim);
  int minBytesPerChar;
  char isUtf8;
  char isUtf16;
};





















































































typedef struct {
  ENCODING initEnc;
  const ENCODING **encPtr;
} INIT_ENCODING;

int XmlParseXmlDecl(int isGeneralTextEntity,
                    const ENCODING *enc,
                    const char *ptr,
                    const char *end,
                    const char **badPtr,
                    const char **versionPtr,
                    const char **versionEndPtr,
                    const char **encodingNamePtr,
                    const ENCODING **namedEncodingPtr,
                    int *standalonePtr);

int XmlInitEncoding(INIT_ENCODING *, const ENCODING **, const char *name);
const ENCODING *XmlGetUtf8InternalEncoding(void);
const ENCODING *XmlGetUtf16InternalEncoding(void);
int  XmlUtf8Encode(int charNumber, char *buf);
int  XmlUtf16Encode(int charNumber, unsigned short *buf);
int XmlSizeOfUnknownEncoding(void);


typedef int (__cdecl *CONVERTER) (void *userData, const char *p);

ENCODING *
XmlInitUnknownEncoding(void *mem,
                       int *table,
                       CONVERTER convert,
                       void *userData);

int XmlParseXmlDeclNS(int isGeneralTextEntity,
                      const ENCODING *enc,
                      const char *ptr,
                      const char *end,
                      const char **badPtr,
                      const char **versionPtr,
                      const char **versionEndPtr,
                      const char **encodingNamePtr,
                      const ENCODING **namedEncodingPtr,
                      int *standalonePtr);

int XmlInitEncodingNS(INIT_ENCODING *, const ENCODING **, const char *name);
const ENCODING *XmlGetUtf8InternalEncodingNS(void);
const ENCODING *XmlGetUtf16InternalEncodingNS(void);
ENCODING *
XmlInitUnknownEncodingNS(void *mem,
                         int *table,
                         CONVERTER convert,
                         void *userData);

}

 const unsigned namingBitmap[] = {
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0x00000000, 0x04000000, 0x87FFFFFE, 0x07FFFFFE,
0x00000000, 0x00000000, 0xFF7FFFFF, 0xFF7FFFFF,
0xFFFFFFFF, 0x7FF3FFFF, 0xFFFFFDFE, 0x7FFFFFFF,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFE00F, 0xFC31FFFF,
0x00FFFFFF, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
0xFFFFFFFF, 0xF80001FF, 0x00000003, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFD740, 0xFFFFFFFB, 0x547F7FFF, 0x000FFFFD,
0xFFFFDFFE, 0xFFFFFFFF, 0xDFFEFFFF, 0xFFFFFFFF,
0xFFFF0003, 0xFFFFFFFF, 0xFFFF199F, 0x033FCFFF,
0x00000000, 0xFFFE0000, 0x027FFFFF, 0xFFFFFFFE,
0x0000007F, 0x00000000, 0xFFFF0000, 0x000707FF,
0x00000000, 0x07FFFFFE, 0x000007FE, 0xFFFE0000,
0xFFFFFFFF, 0x7CFFFFFF, 0x002F7FFF, 0x00000060,
0xFFFFFFE0, 0x23FFFFFF, 0xFF000000, 0x00000003,
0xFFF99FE0, 0x03C5FDFF, 0xB0000000, 0x00030003,
0xFFF987E0, 0x036DFDFF, 0x5E000000, 0x001C0000,
0xFFFBAFE0, 0x23EDFDFF, 0x00000000, 0x00000001,
0xFFF99FE0, 0x23CDFDFF, 0xB0000000, 0x00000003,
0xD63DC7E0, 0x03BFC718, 0x00000000, 0x00000000,
0xFFFDDFE0, 0x03EFFDFF, 0x00000000, 0x00000003,
0xFFFDDFE0, 0x03EFFDFF, 0x40000000, 0x00000003,
0xFFFDDFE0, 0x03FFFDFF, 0x00000000, 0x00000003,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFE, 0x000D7FFF, 0x0000003F, 0x00000000,
0xFEF02596, 0x200D6CAE, 0x0000001F, 0x00000000,
0x00000000, 0x00000000, 0xFFFFFEFF, 0x000003FF,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0xFFFFFFFF, 0xFFFF003F, 0x007FFFFF,
0x0007DAED, 0x50000000, 0x82315001, 0x002C62AB,
0x40000000, 0xF580C900, 0x00000007, 0x02010800,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0x0FFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x03FFFFFF,
0x3F3FFFFF, 0xFFFFFFFF, 0xAAFF3F3F, 0x3FFFFFFF,
0xFFFFFFFF, 0x5FDFFFFF, 0x0FCF1FDC, 0x1FDC1FFF,
0x00000000, 0x00004C40, 0x00000000, 0x00000000,
0x00000007, 0x00000000, 0x00000000, 0x00000000,
0x00000080, 0x000003FE, 0xFFFFFFFE, 0xFFFFFFFF,
0x001FFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0x07FFFFFF,
0xFFFFFFE0, 0x00001FFF, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0x0000003F, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0x0000000F, 0x00000000, 0x00000000,
0x00000000, 0x07FF6000, 0x87FFFFFE, 0x07FFFFFE,
0x00000000, 0x00800000, 0xFF7FFFFF, 0xFF7FFFFF,
0x00FFFFFF, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
0xFFFFFFFF, 0xF80001FF, 0x00030003, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0x0000003F, 0x00000003,
0xFFFFD7C0, 0xFFFFFFFB, 0x547F7FFF, 0x000FFFFD,
0xFFFFDFFE, 0xFFFFFFFF, 0xDFFEFFFF, 0xFFFFFFFF,
0xFFFF007B, 0xFFFFFFFF, 0xFFFF199F, 0x033FCFFF,
0x00000000, 0xFFFE0000, 0x027FFFFF, 0xFFFFFFFE,
0xFFFE007F, 0xBBFFFFFB, 0xFFFF0016, 0x000707FF,
0x00000000, 0x07FFFFFE, 0x0007FFFF, 0xFFFF03FF,
0xFFFFFFFF, 0x7CFFFFFF, 0xFFEF7FFF, 0x03FF3DFF,
0xFFFFFFEE, 0xF3FFFFFF, 0xFF1E3FFF, 0x0000FFCF,
0xFFF99FEE, 0xD3C5FDFF, 0xB080399F, 0x0003FFCF,
0xFFF987E4, 0xD36DFDFF, 0x5E003987, 0x001FFFC0,
0xFFFBAFEE, 0xF3EDFDFF, 0x00003BBF, 0x0000FFC1,
0xFFF99FEE, 0xF3CDFDFF, 0xB0C0398F, 0x0000FFC3,
0xD63DC7EC, 0xC3BFC718, 0x00803DC7, 0x0000FF80,
0xFFFDDFEE, 0xC3EFFDFF, 0x00603DDF, 0x0000FFC3,
0xFFFDDFEC, 0xC3EFFDFF, 0x40603DDF, 0x0000FFC3,
0xFFFDDFEC, 0xC3FFFDFF, 0x00803DCF, 0x0000FFC3,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFE, 0x07FF7FFF, 0x03FF7FFF, 0x00000000,
0xFEF02596, 0x3BFF6CAE, 0x03FF3F5F, 0x00000000,
0x03000000, 0xC2A003FF, 0xFFFFFEFF, 0xFFFE03FF,
0xFEBF0FDF, 0x02FE3FFF, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x1FFF0000, 0x00000002,
0x000000A0, 0x003EFFFE, 0xFFFFFFFE, 0xFFFFFFFF,
0x661FFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0x77FFFFFF,
};

 const unsigned char nmstrtPages[] = {
0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x00,
0x00, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
0x10, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x13,
0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x15, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x17,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x18,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

 const unsigned char namePages[] = {
0x19, 0x03, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x00,
0x00, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
0x10, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x13,
0x26, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x27, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x17,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x18,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

int isNever(const ENCODING *enc, const char *p);

int utf8_isName2(const ENCODING *enc, const char *p);

int utf8_isName3(const ENCODING *enc, const char *p);

int utf8_isNmstrt2(const ENCODING *enc, const char *p);

int utf8_isNmstrt3(const ENCODING *enc, const char *p);

int utf8_isInvalid2(const ENCODING *enc, const char *p);

int utf8_isInvalid3(const ENCODING *enc, const char *p);

int utf8_isInvalid4(const ENCODING *enc, const char *p);

struct normal_encoding {
  ENCODING enc;
  unsigned char type[256];







  int ( *isName2)(const ENCODING *, const char *);
  int ( *isName3)(const ENCODING *, const char *);
  int ( *isName4)(const ENCODING *, const char *);
  int ( *isNmstrt2)(const ENCODING *, const char *);
  int ( *isNmstrt3)(const ENCODING *, const char *);
  int ( *isNmstrt4)(const ENCODING *, const char *);
  int ( *isInvalid2)(const ENCODING *, const char *);
  int ( *isInvalid3)(const ENCODING *, const char *);
  int ( *isInvalid4)(const ENCODING *, const char *);
};

 int  checkCharRefNumber(int);

enum {
  BT_NONXML,
  BT_MALFORM,
  BT_LT,
  BT_AMP,
  BT_RSQB,
  BT_LEAD2,
  BT_LEAD3,
  BT_LEAD4,
  BT_TRAIL,
  BT_CR,
  BT_LF,
  BT_GT,
  BT_QUOT,
  BT_APOS,
  BT_EQUALS,
  BT_QUEST,
  BT_EXCL,
  BT_SOL,
  BT_SEMI,
  BT_NUM,
  BT_LSQB,
  BT_S,
  BT_NMSTRT,
  BT_COLON,
  BT_HEX,
  BT_DIGIT,
  BT_NAME,
  BT_MINUS,
  BT_OTHER, 
  BT_NONASCII, 
  BT_PERCNT,
  BT_LPAR,
  BT_RPAR,
  BT_AST,
  BT_PLUS,
  BT_COMMA,
  BT_VERBAR
};

int normal_scanComment(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanDecl(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_checkPiTarget(const ENCODING *enc, const char *ptr, const char *end, int *tokPtr);

int normal_scanPi(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanCdataSection(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_cdataSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanEndTag(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanHexCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanAtts(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanLt(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_contentTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanPercent(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanPoundName(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanLit(int open, const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_prologTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_attributeValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_entityValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_ignoreSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_isPublicId(const ENCODING *enc, const char *ptr, const char *end, const char **badPtr);

int normal_getAtts(const ENCODING *enc, const char *ptr, int attsMax, ATTRIBUTE *atts);

int normal_charRefNumber(const ENCODING *enc, const char *ptr);

int normal_predefinedEntityName(const ENCODING *enc, const char *ptr, const char *end);

int normal_sameName(const ENCODING *enc, const char *ptr1, const char *ptr2);

int normal_nameMatchesAscii(const ENCODING *enc, const char *ptr1, const char *end1, const char *ptr2);

int normal_nameLength(const ENCODING *enc, const char *ptr);

const char * normal_skipS(const ENCODING *enc, const char *ptr);

void normal_updatePosition(const ENCODING *enc, const char *ptr, const char *end, POSITION *pos);

enum {  
  UTF8_cval1 = 0x00,
  UTF8_cval2 = 0xc0,
  UTF8_cval3 = 0xe0,
  UTF8_cval4 = 0xf0
};

void utf8_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void utf8_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

 const struct normal_encoding utf8_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {




 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,





 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

 const struct normal_encoding utf8_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {





 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,






 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

 const struct normal_encoding internal_utf8_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {





 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,





 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

 const struct normal_encoding internal_utf8_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, utf8_toUtf8, utf8_toUtf16, 1, 1, 0 },
  {






 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,






 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_TRAIL, BT_TRAIL, BT_TRAIL, BT_TRAIL,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD2, BT_LEAD2, BT_LEAD2, BT_LEAD2,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD3, BT_LEAD3, BT_LEAD3, BT_LEAD3,
 BT_LEAD4, BT_LEAD4, BT_LEAD4, BT_LEAD4,
 BT_LEAD4, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_MALFORM, BT_MALFORM,
  },
   utf8_isName2, utf8_isName3, isNever, utf8_isNmstrt2, utf8_isNmstrt3, isNever, utf8_isInvalid2, utf8_isInvalid3, utf8_isInvalid4
};

void latin1_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void latin1_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

 const struct normal_encoding latin1_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, latin1_toUtf8, latin1_toUtf16, 1, 0, 0 },
  {




 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,




 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },
  
};

 const struct normal_encoding latin1_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, latin1_toUtf8, latin1_toUtf16, 1, 0, 0 },
  {





 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,





 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },
  
};

void ascii_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

 const struct normal_encoding ascii_encoding_ns = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, ascii_toUtf8, latin1_toUtf16, 1, 1, 0 },
  {




 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,

  },
  
};

 const struct normal_encoding ascii_encoding = {
  { { normal_prologTok, normal_contentTok, normal_cdataSectionTok , normal_ignoreSectionTok }, { normal_attributeValueTok, normal_entityValueTok }, normal_sameName, normal_nameMatchesAscii, normal_nameLength, normal_skipS, normal_getAtts, normal_charRefNumber, normal_predefinedEntityName, normal_updatePosition, normal_isPublicId, ascii_toUtf8, latin1_toUtf16, 1, 1, 0 },
  {





 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,


  },
  
};

int unicode_byte_type(char hi, char lo);

void  little2_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void  little2_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

void  big2_toUtf8(const ENCODING *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim);

void  big2_toUtf16(const ENCODING *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim);

int little2_scanComment(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanDecl(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_checkPiTarget(const ENCODING *enc, const char *ptr, const char *end, int *tokPtr);

int little2_scanPi(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanCdataSection(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_cdataSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanEndTag(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanHexCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanAtts(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanLt(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_contentTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanPercent(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanPoundName(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_scanLit(int open, const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_prologTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_attributeValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_entityValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_ignoreSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int little2_isPublicId(const ENCODING *enc, const char *ptr, const char *end, const char **badPtr);

int little2_getAtts(const ENCODING *enc, const char *ptr, int attsMax, ATTRIBUTE *atts);

int little2_charRefNumber(const ENCODING *enc, const char *ptr);

int little2_predefinedEntityName(const ENCODING *enc, const char *ptr, const char *end);

int little2_sameName(const ENCODING *enc, const char *ptr1, const char *ptr2);

int little2_nameMatchesAscii(const ENCODING *enc, const char *ptr1, const char *end1, const char *ptr2);

int little2_nameLength(const ENCODING *enc, const char *ptr);

const char * little2_skipS(const ENCODING *enc, const char *ptr);

void little2_updatePosition(const ENCODING *enc, const char *ptr, const char *end, POSITION *pos);

 const struct normal_encoding little2_encoding_ns = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0,

    1


  },
  {




 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,




 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },
  
};

 const struct normal_encoding little2_encoding = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0,

    1


  },
  {





 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_CR, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,





 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },
  
};

 const struct normal_encoding internal_little2_encoding_ns = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0, 1 },
  {





 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_COLON, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,




 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },
  
};

 const struct normal_encoding internal_little2_encoding = {
  { { little2_prologTok, little2_contentTok, little2_cdataSectionTok , little2_ignoreSectionTok }, { little2_attributeValueTok, little2_entityValueTok }, little2_sameName, little2_nameMatchesAscii, little2_nameLength, little2_skipS, little2_getAtts, little2_charRefNumber, little2_predefinedEntityName, little2_updatePosition, little2_isPublicId, little2_toUtf8, little2_toUtf16, 2, 0, 1 },
  {






 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_S, BT_LF, BT_NONXML,
 BT_NONXML, BT_S, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_NONXML, BT_NONXML, BT_NONXML, BT_NONXML,
 BT_S, BT_EXCL, BT_QUOT, BT_NUM,
 BT_OTHER, BT_PERCNT, BT_AMP, BT_APOS,
 BT_LPAR, BT_RPAR, BT_AST, BT_PLUS,
 BT_COMMA, BT_MINUS, BT_NAME, BT_SOL,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_DIGIT, BT_DIGIT,
 BT_DIGIT, BT_DIGIT, BT_NMSTRT, BT_SEMI,
 BT_LT, BT_EQUALS, BT_GT, BT_QUEST,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_LSQB,
 BT_OTHER, BT_RSQB, BT_OTHER, BT_NMSTRT,
 BT_OTHER, BT_HEX, BT_HEX, BT_HEX,
 BT_HEX, BT_HEX, BT_HEX, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_VERBAR, BT_OTHER, BT_OTHER, BT_OTHER,





 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_OTHER, BT_NMSTRT, BT_OTHER, BT_NAME,
 BT_OTHER, BT_OTHER, BT_NMSTRT, BT_OTHER,
 BT_OTHER, BT_OTHER, BT_OTHER, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_OTHER,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
 BT_NMSTRT, BT_NMSTRT, BT_NMSTRT, BT_NMSTRT,
  },
  
};

int big2_scanComment(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanDecl(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_checkPiTarget(const ENCODING *enc, const char *ptr, const char *end, int *tokPtr);

int big2_scanPi(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanCdataSection(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_cdataSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanEndTag(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanHexCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanAtts(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanLt(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_contentTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanPercent(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanPoundName(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_scanLit(int open, const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_prologTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_attributeValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_entityValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_ignoreSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int big2_isPublicId(const ENCODING *enc, const char *ptr, const char *end, const char **badPtr);

int big2_getAtts(const ENCODING *enc, const char *ptr, int attsMax, ATTRIBUTE *atts);

int big2_charRefNumber(const ENCODING *enc, const char *ptr);

// referenced game functions/data:

 int 
big2_predefinedEntityName(const ENCODING *enc, const char *ptr,
                             const char *end)
{
  switch ((end - ptr)/2) {
  case 2:
    if (((ptr + 2)[0] == 0 && (ptr + 2)[1] == 0x74)) {
      switch (((ptr)[0] == 0 ? (ptr)[1] : -1)) {
      case 0x6C:
        return 0x3C;
      case 0x67:
        return 0x3E;
      }
    }
    break;
  case 3:
    if (((ptr)[0] == 0 && (ptr)[1] == 0x61)) {
      ptr += 2;
      if (((ptr)[0] == 0 && (ptr)[1] == 0x6D)) {
        ptr += 2;
        if (((ptr)[0] == 0 && (ptr)[1] == 0x70))
          return 0x26;
      }
    }
    break;
  case 4:
    switch (((ptr)[0] == 0 ? (ptr)[1] : -1)) {
    case 0x71:
      ptr += 2;
      if (((ptr)[0] == 0 && (ptr)[1] == 0x75)) {
        ptr += 2;
        if (((ptr)[0] == 0 && (ptr)[1] == 0x6F)) {
          ptr += 2;
          if (((ptr)[0] == 0 && (ptr)[1] == 0x74))
            return 0x22;
        }
      }
      break;
    case 0x61:
      ptr += 2;
      if (((ptr)[0] == 0 && (ptr)[1] == 0x70)) {
        ptr += 2;
        if (((ptr)[0] == 0 && (ptr)[1] == 0x6F)) {
          ptr += 2;
          if (((ptr)[0] == 0 && (ptr)[1] == 0x73))
            return 0x27;
        }
      }
      break;
    }
  }
  return 0;
}
}   // namespace f4m_14244ae40
