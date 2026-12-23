// src/f4staging/f4blk_141b60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x141b65410
namespace f4m_141b65410 {
// deflateBound: zlib 1.2.7 (src: zlibVersion returns "1.2.7" at 0x142c57bb0;
// exact upstream deflate.c source recovered from the zlib 1.2.7 tag).
// uLong is unsigned long, 32-bit under the Win64 ABI.
typedef unsigned char zByte;
typedef unsigned int zUInt;
typedef unsigned long zULong;

struct ZGzHeader {
    int     text;       // 0x00
    zULong  time;       // 0x04
    int     xflags;     // 0x08
    int     os;         // 0x0c
    zByte  *extra;      // 0x10
    zUInt   extra_len;  // 0x18
    zUInt   extra_max;  // 0x1c
    zByte  *name;       // 0x20
    zUInt   name_max;   // 0x28
    zByte  *comment;    // 0x30
    zUInt   comm_max;   // 0x38
    int     hcrc;       // 0x3c
    int     done;       // 0x40
};

struct ZStream {
    zByte  *next_in;    // 0x00
    zUInt   avail_in;   // 0x08
    zULong  total_in;   // 0x0c
    zByte  *next_out;   // 0x10
    zUInt   avail_out;  // 0x18
    zULong  total_out;  // 0x1c
    char   *msg;        // 0x20
    void   *state;      // 0x28
    void   *zalloc;     // 0x30
    void   *zfree;      // 0x38
    void   *opaque;     // 0x40
    int     data_type;  // 0x48
    zULong  adler;      // 0x4c
    zULong  reserved;   // 0x50
};

struct ZDeflateState {
    void       *strm;            // 0x00
    int         status;          // 0x08
    zByte      *pending_buf;     // 0x10
    zULong      pending_buf_size;// 0x18
    zByte      *pending_out;     // 0x20
    zUInt       pending;         // 0x28
    int         wrap;            // 0x2c
    ZGzHeader  *gzhead;          // 0x30
    zUInt       gzindex;         // 0x38
    zByte       method;          // 0x3c
    int         last_flush;      // 0x40
    zUInt       w_size;          // 0x44
    zUInt       w_bits;          // 0x48
    zUInt       w_mask;          // 0x4c
    zByte      *window;          // 0x50
    zULong      window_size;     // 0x58
    zUInt      *prev;            // 0x60
    zUInt      *head;            // 0x68
    zUInt       ins_h;           // 0x70
    zUInt       hash_size;       // 0x74
    zUInt       hash_bits;       // 0x78
    zUInt       hash_mask;       // 0x7c
    zUInt       hash_shift;      // 0x80
    long        block_start;     // 0x84
    zUInt       match_length;    // 0x88
    zUInt       prev_match;      // 0x8c
    int         match_available; // 0x90
    zUInt       strstart;        // 0x94
};

extern "C" zULong deflateBound(ZStream *strm, zULong sourceLen)
{
    ZDeflateState *s;
    zULong complen, wraplen;
    zByte *str;

    complen = sourceLen + ((sourceLen + 7) >> 3) + ((sourceLen + 63) >> 6) + 5;
    if (strm == 0 || strm->state == 0)
        return complen + 6;

    s = (ZDeflateState *)strm->state;
    switch (s->wrap) {
    case 0:
        wraplen = 0;
        break;
    case 1:
        wraplen = 6 + (s->strstart ? 4 : 0);
        break;
    case 2:
        wraplen = 18;
        if (s->gzhead != 0) {
            if (s->gzhead->extra != 0)
                wraplen += 2 + s->gzhead->extra_len;
            str = s->gzhead->name;
            if (str != 0) {
                do {
                    wraplen++;
                } while (*str++);
            }
            str = s->gzhead->comment;
            if (str != 0) {
                do {
                    wraplen++;
                } while (*str++);
            }
            if (s->gzhead->hcrc)
                wraplen += 2;
        }
        break;
    default:
        wraplen = 6;
    }

    if (s->w_bits != 15 || s->hash_bits != 8 + 7)
        return complen + wraplen;

    return sourceLen + (sourceLen >> 12) + (sourceLen >> 14) +
           (sourceLen >> 25) + 13 - 6 + wraplen;
}
}   // namespace f4m_141b65410

// @f4 0x141b65520
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b65520 {
// deflateCopy  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT FUN_141b64ae0 (z_streamp strm, int flush);

ZEXTERN int ZEXPORT FUN_141b657d0 (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT FUN_141b65db0 (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT FUN_141b65de0 (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL FUN_141b6a210 (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b69e60 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b6a280 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " FUN_141b64ae0 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
local block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
block_state FUN_141b66380    (deflate_state *s, int flush);
block_state FUN_141b66150   (deflate_state *s, int flush);
void FUN_141b66a10        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
void FUN_141b66990  (z_streamp strm);
int FUN_141b66ca0        (z_streamp strm, Bytef *buf, unsigned size);
uInt FUN_141b66ac0  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

local void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

int ZEXPORT deflateCopy(z_streamp dest, z_streamp source)

{
#ifdef MAXSEG_64K
    return Z_STREAM_ERROR;
#else
    deflate_state *ds;
    deflate_state *ss;
    ushf *overlay;

    if (source == Z_NULL || dest == Z_NULL || source->state == Z_NULL) {
        return Z_STREAM_ERROR;
    }

    ss = source->state;

    zmemcpy((voidpf)dest, (voidpf)source, sizeof(z_stream));

    ds = (deflate_state *) ZALLOC(dest, 1, sizeof(deflate_state));
    if (ds == Z_NULL) return Z_MEM_ERROR;
    dest->state = (struct internal_state FAR *) ds;
    zmemcpy((voidpf)ds, (voidpf)ss, sizeof(deflate_state));
    ds->strm = dest;

    ds->window = (Bytef *) ZALLOC(dest, ds->w_size, 2*sizeof(Byte));
    ds->prev   = (Posf *)  ZALLOC(dest, ds->w_size, sizeof(Pos));
    ds->head   = (Posf *)  ZALLOC(dest, ds->hash_size, sizeof(Pos));
    overlay = (ushf *) ZALLOC(dest, ds->lit_bufsize, sizeof(ush)+2);
    ds->pending_buf = (uchf *) overlay;

    if (ds->window == Z_NULL || ds->prev == Z_NULL || ds->head == Z_NULL ||
        ds->pending_buf == Z_NULL) {
        FUN_141b657d0 (dest);
        return Z_MEM_ERROR;
    }
     
    zmemcpy(ds->window, ss->window, ds->w_size * 2 * sizeof(Byte));
    zmemcpy((voidpf)ds->prev, (voidpf)ss->prev, ds->w_size * sizeof(Pos));
    zmemcpy((voidpf)ds->head, (voidpf)ss->head, ds->hash_size * sizeof(Pos));
    zmemcpy(ds->pending_buf, ss->pending_buf, (uInt)ds->pending_buf_size);

    ds->pending_out = ds->pending_buf + (ss->pending_out - ss->pending_buf);
    ds->d_buf = overlay + ds->lit_bufsize/sizeof(ush);
    ds->l_buf = ds->pending_buf + (1+sizeof(ush))*ds->lit_bufsize;

    ds->l_desc.dyn_tree = ds->dyn_ltree;
    ds->d_desc.dyn_tree = ds->dyn_dtree;
    ds->bl_desc.dyn_tree = ds->bl_tree;

    return Z_OK;
#endif  
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

local block_state deflate_stored(deflate_state *s, int flush)
{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b65520
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b657d0
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b657d0 {
// deflateEnd  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT FUN_141b64ae0 (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT FUN_141b65db0 (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT FUN_141b65de0 (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL FUN_141b6a210 (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b69e60 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b6a280 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " FUN_141b64ae0 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
local block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
block_state FUN_141b66380    (deflate_state *s, int flush);
block_state FUN_141b66150   (deflate_state *s, int flush);
void FUN_141b66a10        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
void FUN_141b66990  (z_streamp strm);
int FUN_141b66ca0        (z_streamp strm, Bytef *buf, unsigned size);
uInt FUN_141b66ac0  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

local void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

int ZEXPORT deflateEnd(z_streamp strm)

{
    int status;

    if (strm == Z_NULL || strm->state == Z_NULL) return Z_STREAM_ERROR;

    status = strm->state->status;
    if (status != INIT_STATE &&
        status != EXTRA_STATE &&
        status != NAME_STATE &&
        status != COMMENT_STATE &&
        status != HCRC_STATE &&
        status != BUSY_STATE &&
        status != FINISH_STATE) {
      return Z_STREAM_ERROR;
    }

    TRY_FREE(strm, strm->state->pending_buf);
    TRY_FREE(strm, strm->state->head);
    TRY_FREE(strm, strm->state->prev);
    TRY_FREE(strm, strm->state->window);

    ZFREE(strm, strm->state);
    strm->state = Z_NULL;

    return status == BUSY_STATE ? Z_DATA_ERROR : Z_OK;
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

local block_state deflate_stored(deflate_state *s, int flush)
{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b657d0
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b658b0
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b658b0 {
// deflateInit2_  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT FUN_141b64ae0 (z_streamp strm, int flush);

ZEXTERN int ZEXPORT FUN_141b657d0 (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT FUN_141b65db0 (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT FUN_141b65de0 (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL FUN_141b6a210 (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b69e60 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b6a280 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " FUN_141b64ae0 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
local block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
block_state FUN_141b66380    (deflate_state *s, int flush);
block_state FUN_141b66150   (deflate_state *s, int flush);
void FUN_141b66a10        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
void FUN_141b66990  (z_streamp strm);
int FUN_141b66ca0        (z_streamp strm, Bytef *buf, unsigned size);
uInt FUN_141b66ac0  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

int ZEXPORT deflateInit2_(z_streamp strm, int level, int method, int windowBits, int memLevel, int strategy, const char *version, int stream_size)

{
    deflate_state *s;
    int wrap = 1;
    static const char my_version[] = ZLIB_VERSION;

    ushf *overlay;

    if (version == Z_NULL || version[0] != my_version[0] ||
        stream_size != sizeof(z_stream)) {
        return Z_VERSION_ERROR;
    }
    if (strm == Z_NULL) return Z_STREAM_ERROR;

    strm->msg = Z_NULL;
    if (strm->zalloc == (alloc_func)0) {
        strm->zalloc = FUN_141b68c00;
        strm->opaque = (voidpf)0;
    }
    if (strm->zfree == (free_func)0)
        strm->zfree = FUN_141b68c10;

    if (level == Z_DEFAULT_COMPRESSION) level = 6;

    if (windowBits < 0) {  
        wrap = 0;
        windowBits = -windowBits;
    }
#ifdef GZIP
    else if (windowBits > 15) {
        wrap = 2;        
        windowBits -= 16;
    }
#endif
    if (memLevel < 1 || memLevel > MAX_MEM_LEVEL || method != Z_DEFLATED ||
        windowBits < 8 || windowBits > 15 || level < 0 || level > 9 ||
        strategy < 0 || strategy > Z_FIXED) {
        return Z_STREAM_ERROR;
    }
    if (windowBits == 8) windowBits = 9;   
    s = (deflate_state *) ZALLOC(strm, 1, sizeof(deflate_state));
    if (s == Z_NULL) return Z_MEM_ERROR;
    strm->state = (struct internal_state FAR *)s;
    s->strm = strm;

    s->wrap = wrap;
    s->gzhead = Z_NULL;
    s->w_bits = windowBits;
    s->w_size = 1 << s->w_bits;
    s->w_mask = s->w_size - 1;

    s->hash_bits = memLevel + 7;
    s->hash_size = 1 << s->hash_bits;
    s->hash_mask = s->hash_size - 1;
    s->hash_shift =  ((s->hash_bits+MIN_MATCH-1)/MIN_MATCH);

    s->window = (Bytef *) ZALLOC(strm, s->w_size, 2*sizeof(Byte));
    s->prev   = (Posf *)  ZALLOC(strm, s->w_size, sizeof(Pos));
    s->head   = (Posf *)  ZALLOC(strm, s->hash_size, sizeof(Pos));

    s->high_water = 0;       

    s->lit_bufsize = 1 << (memLevel + 6);  

    overlay = (ushf *) ZALLOC(strm, s->lit_bufsize, sizeof(ush)+2);
    s->pending_buf = (uchf *) overlay;
    s->pending_buf_size = (ulg)s->lit_bufsize * (sizeof(ush)+2L);

    if (s->window == Z_NULL || s->prev == Z_NULL || s->head == Z_NULL ||
        s->pending_buf == Z_NULL) {
        s->status = FINISH_STATE;
        strm->msg = (char*)ERR_MSG(Z_MEM_ERROR);
        FUN_141b657d0 (strm);
        return Z_MEM_ERROR;
    }
    s->d_buf = overlay + s->lit_bufsize/sizeof(ush);
    s->l_buf = s->pending_buf + (1+sizeof(ush))*s->lit_bufsize;

    s->level = level;
    s->strategy = strategy;
    s->method = (Byte)method;

    return FUN_141b65db0(strm);
}

local void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

local block_state deflate_stored(deflate_state *s, int flush)
{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b658b0
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b65b40
namespace f4m_141b65b40 {
// addr: 0x141b65b40
// src: reasoned from disassembly of argument forwarding

void FUN_141b658b0(void* a, void* b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, void* g, uint32_t h);

void FUN_141b65b40(void* arg0, void* arg1, void* arg2, uint32_t arg3)
{
    FUN_141b658b0(arg0, arg1, 8, 15, 8, 0, arg2, arg3);
}
}   // namespace f4m_141b65b40

// @f4 0x141b65b80
namespace f4m_141b65b80 {
// src: reasoned
struct Entry141b65b80 { uint16_t w0, w1, w2, w3; uint64_t key; };
struct State141b65b80 { char pad[0xa4]; uint32_t f_a4; uint32_t f_a8; int32_t cur; uint32_t mode; uint32_t f_b4; uint32_t f_b8; };
struct Obj141b65b80 { char pad0[0xc]; uint32_t f_c; char pad1[0x28 - 0x10]; State141b65b80* state; };
extern Entry141b65b80 DAT_142e10510[];
extern int FUN_141b64ae0(Obj141b65b80* self, int arg);

int FUN_141b65b80(Obj141b65b80* self, int idx, uint32_t mode)
{
    int result = 0;
    if (self) {
        State141b65b80* s = self->state;
        if (s) {
            bool ok = true;
            if (idx == -1) idx = idx + 7;
            else if ((uint32_t)idx > 9) ok = false;
            if (ok && mode <= 4) {
                if (mode != s->mode || DAT_142e10510[s->cur].key != DAT_142e10510[idx].key) {
                    if (self->f_c != 0) result = FUN_141b64ae0(self, 5);
                }
                if (s->cur != idx) {
                    s->cur = idx;
                    s->f_a8 = DAT_142e10510[idx].w1;
                    s->f_b4 = DAT_142e10510[idx].w0;
                    s->f_b8 = DAT_142e10510[idx].w2;
                    s->f_a4 = DAT_142e10510[idx].w3;
                }
                s->mode = mode;
                return result;
            }
        }
    }
    return -2;
}
}   // namespace f4m_141b65b80

// @f4 0x141b65c90
namespace f4m_141b65c90 {
// zlib 1.2.7 zlib.h / deflate.h: the stream, the gzip header and the deflate state.
struct internal_state;
struct static_tree_desc_s;

struct z_stream_s {
    unsigned char* next_in;
    unsigned avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
};

struct gz_header_s;

struct ct_data_s {
    union {
        unsigned short freq;
        unsigned short code;
    } fc;
    union {
        unsigned short dad;
        unsigned short len;
    } dl;
};

struct tree_desc_s {
    ct_data_s* dyn_tree;
    int max_code;
    static_tree_desc_s* stat_desc;
};

struct internal_state {
    z_stream_s* strm;
    int status;
    unsigned char* pending_buf;
    unsigned long pending_buf_size;
    unsigned char* pending_out;
    unsigned pending;
    int wrap;
    gz_header_s* gzhead;
    unsigned gzindex;
    unsigned char method;
    int last_flush;
    unsigned w_size;
    unsigned w_bits;
    unsigned w_mask;
    unsigned char* window;
    unsigned long window_size;
    unsigned short* prev;
    unsigned short* head;
    unsigned ins_h;
    unsigned hash_size;
    unsigned hash_bits;
    unsigned hash_mask;
    unsigned hash_shift;
    long block_start;
    unsigned match_length;
    unsigned prev_match;
    int match_available;
    unsigned strstart;
    unsigned match_start;
    unsigned lookahead;
    unsigned prev_length;
    unsigned max_chain_length;
    unsigned max_lazy_match;
    int level;
    int strategy;
    unsigned good_match;
    int nice_match;
    ct_data_s dyn_ltree[573];
    ct_data_s dyn_dtree[61];
    ct_data_s bl_tree[39];
    tree_desc_s l_desc;
    tree_desc_s d_desc;
    tree_desc_s bl_desc;
    unsigned short bl_count[16];
    int heap[573];
    int heap_len;
    int heap_max;
    unsigned char depth[573];
    unsigned char* l_buf;
    unsigned lit_bufsize;
    unsigned last_lit;
    unsigned short* d_buf;
    unsigned long opt_len;
    unsigned long static_len;
    unsigned matches;
    unsigned insert;
    unsigned short bi_buf;
    int bi_valid;
    unsigned long high_water;
};

// src: zlib 1.2.7 deflate.c, deflatePending (bytes and bits of output not yet flushed)
int deflatePending(z_stream_s* strm, unsigned* pending, int* bits)
{
    if (strm == 0 || strm->state == 0)
        return -2;
    if (pending != 0)
        *pending = strm->state->pending;
    if (bits != 0)
        *bits = strm->state->bi_valid;
    return 0;
}
}   // namespace f4m_141b65c90

// @f4 0x141b65cd0
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b65cd0 {
// deflatePrime  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT FUN_141b64ae0 (z_streamp strm, int flush);

ZEXTERN int ZEXPORT FUN_141b657d0 (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT FUN_141b65db0 (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT FUN_141b65de0 (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL FUN_141b6a210 (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b69e60 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b6a280 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " FUN_141b64ae0 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
local block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
block_state FUN_141b66380    (deflate_state *s, int flush);
block_state FUN_141b66150   (deflate_state *s, int flush);
void FUN_141b66a10        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
void FUN_141b66990  (z_streamp strm);
int FUN_141b66ca0        (z_streamp strm, Bytef *buf, unsigned size);
uInt FUN_141b66ac0  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

int ZEXPORT deflatePrime(z_streamp strm, int bits, int value)

{
    deflate_state *s;
    int put;

    if (strm == Z_NULL || strm->state == Z_NULL) return Z_STREAM_ERROR;
    s = strm->state;
    if ((Bytef *)(s->d_buf) < s->pending_out + ((Buf_size + 7) >> 3))
        return Z_BUF_ERROR;
    do {
        put = Buf_size - s->bi_valid;
        if (put > bits)
            put = bits;
        s->bi_buf |= (ush)((value & ((1 << put) - 1)) << s->bi_valid);
        s->bi_valid += put;
        FUN_141b69f80(s);
        value >>= put;
        bits -= put;
    } while (bits);
    return Z_OK;
}

local void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

local block_state deflate_stored(deflate_state *s, int flush)
{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b65cd0
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b65db0
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b65db0 {
// deflateReset  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT FUN_141b64ae0 (z_streamp strm, int flush);

ZEXTERN int ZEXPORT FUN_141b657d0 (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT FUN_141b65de0 (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL FUN_141b6a210 (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b69e60 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b6a280 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " FUN_141b64ae0 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
local block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
block_state FUN_141b66380    (deflate_state *s, int flush);
block_state FUN_141b66150   (deflate_state *s, int flush);
void FUN_141b66a10        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
void FUN_141b66990  (z_streamp strm);
int FUN_141b66ca0        (z_streamp strm, Bytef *buf, unsigned size);
uInt FUN_141b66ac0  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

int ZEXPORT deflateReset(z_streamp strm)

{
    int ret;

    ret = FUN_141b65de0(strm);
    if (ret == Z_OK)
        FUN_141b66a10(strm->state);
    return ret;
}

local void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

local block_state deflate_stored(deflate_state *s, int flush)
{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b65db0
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b65de0
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b65de0 {
// deflateResetKeep  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT FUN_141b64ae0 (z_streamp strm, int flush);

ZEXTERN int ZEXPORT FUN_141b657d0 (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT FUN_141b65db0 (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL FUN_141b6a210 (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b69e60 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b6a280 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " FUN_141b64ae0 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
local block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
block_state FUN_141b66380    (deflate_state *s, int flush);
block_state FUN_141b66150   (deflate_state *s, int flush);
void FUN_141b66a10        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
void FUN_141b66990  (z_streamp strm);
int FUN_141b66ca0        (z_streamp strm, Bytef *buf, unsigned size);
uInt FUN_141b66ac0  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

int ZEXPORT deflateResetKeep(z_streamp strm)

{
    deflate_state *s;

    if (strm == Z_NULL || strm->state == Z_NULL ||
        strm->zalloc == (alloc_func)0 || strm->zfree == (free_func)0) {
        return Z_STREAM_ERROR;
    }

    strm->total_in = strm->total_out = 0;
    strm->msg = Z_NULL;  
    strm->data_type = Z_UNKNOWN;

    s = (deflate_state *)strm->state;
    s->pending = 0;
    s->pending_out = s->pending_buf;

    if (s->wrap < 0) {
        s->wrap = -s->wrap;  
    }
    s->status = s->wrap ? INIT_STATE : BUSY_STATE;
    strm->adler =
#ifdef GZIP
        s->wrap == 2 ? FUN_141b68310(0L, Z_NULL, 0) :
#endif
        FUN_141b67f40(0L, Z_NULL, 0);
    s->last_flush = Z_NO_FLUSH;

    FUN_141b6a210(s);

    return Z_OK;
}

local void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

local block_state deflate_stored(deflate_state *s, int flush)
{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b65de0
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b65eb0
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b65eb0 {
// deflateSetDictionary  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT FUN_141b64ae0 (z_streamp strm, int flush);

ZEXTERN int ZEXPORT FUN_141b657d0 (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT FUN_141b65db0 (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT FUN_141b67f40 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT FUN_141b68310   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT FUN_141b65de0 (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL FUN_141b68c00 (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL FUN_141b68c10  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL FUN_141b6a210 (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b69e60 (deflate_state *s);
void ZLIB_INTERNAL FUN_141b6a280 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " FUN_141b64ae0 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
local block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
block_state FUN_141b66380    (deflate_state *s, int flush);
block_state FUN_141b66150   (deflate_state *s, int flush);
void FUN_141b66a10        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
void FUN_141b66990  (z_streamp strm);
int FUN_141b66ca0        (z_streamp strm, Bytef *buf, unsigned size);
uInt FUN_141b66ac0  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

int ZEXPORT deflateSetDictionary(z_streamp strm, const Bytef *dictionary, uInt dictLength)

{
    deflate_state *s;
    uInt str, n;
    int wrap;
    unsigned avail;
    unsigned char *next;

    if (strm == Z_NULL || strm->state == Z_NULL || dictionary == Z_NULL)
        return Z_STREAM_ERROR;
    s = strm->state;
    wrap = s->wrap;
    if (wrap == 2 || (wrap == 1 && s->status != INIT_STATE) || s->lookahead)
        return Z_STREAM_ERROR;

    if (wrap == 1)
        strm->adler = FUN_141b67f40(strm->adler, dictionary, dictLength);
    s->wrap = 0;                     

    if (dictLength >= s->w_size) {
        if (wrap == 0) {             
            CLEAR_HASH(s);
            s->strstart = 0;
            s->block_start = 0L;
            s->insert = 0;
        }
        dictionary += dictLength - s->w_size;   
        dictLength = s->w_size;
    }

    avail = strm->avail_in;
    next = strm->next_in;
    strm->avail_in = dictLength;
    strm->next_in = (Bytef *)dictionary;
    FUN_141b66740(s);
    while (s->lookahead >= MIN_MATCH) {
        str = s->strstart;
        n = s->lookahead - (MIN_MATCH-1);
        do {
            UPDATE_HASH(s, s->ins_h, s->window[str + MIN_MATCH-1]);
            s->prev[str & s->w_mask] = s->head[s->ins_h];
            s->head[s->ins_h] = (Pos)str;
            str++;
        } while (--n);
        s->strstart = str;
        s->lookahead = MIN_MATCH-1;
        FUN_141b66740(s);
    }
    s->strstart += s->lookahead;
    s->block_start = (long)s->strstart;
    s->insert = s->lookahead;
    s->lookahead = 0;
    s->match_length = s->prev_length = MIN_MATCH-1;
    s->match_available = 0;
    strm->next_in = next;
    strm->avail_in = avail;
    s->wrap = wrap;
    return Z_OK;
}

local void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

local block_state deflate_stored(deflate_state *s, int flush)
{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

local block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = FUN_141b66ac0 (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b65eb0
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")
