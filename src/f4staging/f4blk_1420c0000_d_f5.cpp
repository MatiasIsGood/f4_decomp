// src/f4staging/f4blk_1420c0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x1420cd380
namespace f4m_1420cd380 {
// src: PC_PDB_2019 0x1420cd380 (function name, parameter and local names)
// src: PDB 1.10.155 (the helpers' names, parameters and the local u)
namespace Scaleform
{
    // src: PDB 1.10.155 (function name and parameters)
    inline char* SFitoa(int val, char* dest, unsigned __int64 destsize, int radix)
    {
        _itoa_s(val, dest, destsize, radix);
        return dest;
    }

    // src: PDB 1.10.155 (function name and parameter)
    inline unsigned __int64 SFstrlen(const char* str)
    {
        return strlen(str);
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (class, Copy)
        class MemUtil
        {
        public:
            static void* Copy(void* to, const void* from, unsigned __int64 size) { return memcpy(to, from, size); }
        };
    }

    // src: PDB 1.10.155 (function name)
    unsigned __int64 SFsprintf(char* dest, unsigned __int64 destsize, const char* format, ...);

    namespace GFx
    {
        namespace NumberUtil
        {
            // src: PDB 1.10.155 (function name, parameter, the local u): all exponent bits set and a fraction
            inline bool IsNaN(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return (u.bits & 0x7FF0000000000000ull) == 0x7FF0000000000000ull && (u.bits & 0xFFFFFFFFFFFFFull) != 0;
            }

            // src: PDB 1.10.155 (function name, parameter, the local u)
            inline bool IsPOSITIVE_INFINITY(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return u.bits == 0x7FF0000000000000ull;
            }

            // src: PDB 1.10.155 (function name, parameter, the local u)
            inline bool IsNEGATIVE_INFINITY(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return u.bits == 0xFFF0000000000000ull;
            }
        }

        namespace AS3
        {
            // Writes val into buffer the way ECMA-262 9.8.1 turns a number into a string and returns its length:
            // integers directly; otherwise with up to 16 significant digits (more for large values), a point for a
            // comma, no leading zeros in the exponent, and small negative exponents (down to e-6) written out as
            // leading zeros.
            unsigned __int64 SF_ECMA_dtostr(char* buffer, int bufflen, double val)
            {
                const int whole = static_cast<int>(val);
                if (val == whole)
                {
                    SFitoa(whole, buffer, bufflen, 10);
                    return SFstrlen(buffer);
                }

                if (NumberUtil::IsNaN(val))
                {
                    Alg::MemUtil::Copy(buffer, "NaN", 4);
                    return 3;
                }
                if (NumberUtil::IsPOSITIVE_INFINITY(val))
                {
                    Alg::MemUtil::Copy(buffer, "Infinity", sizeof("Infinity"));
                    return sizeof("Infinity") - 1;
                }
                if (NumberUtil::IsNEGATIVE_INFINITY(val))
                {
                    Alg::MemUtil::Copy(buffer, "-Infinity", sizeof("-Infinity"));
                    return sizeof("-Infinity") - 1;
                }

                char temp[40] = { 0 };
                char* out;
                char* in;

                // values from 1e16 up to 1e21 keep all their integer digits (17 to 21); the others 16 at most, the
                // digits a double holds exactly
                char format[] = "%.16g";
                const double magnitude = fabs(val);
                if (magnitude >= 1.0e16 && magnitude < 1.0e21)
                {
                    format[3] = '7';
                    if (magnitude >= 1.0e17)
                    {
                        format[3] = '8';
                        if (magnitude >= 1.0e18)
                        {
                            format[3] = '9';
                            if (magnitude >= 1.0e19)
                            {
                                format[2] = '2';
                                format[3] = '0';
                                if (magnitude >= 1.0e20)
                                {
                                    format[2] = '2';
                                    format[3] = '1';
                                }
                            }
                        }
                    }
                }

                const int length = static_cast<int>(SFsprintf(temp, sizeof(temp), format, val));

                // without an exponent, a last digit that follows zeros after the point is rounding noise: cut it off
                // with the zeros
                {
                    bool hasExponent = false;
                    for (int at = 0; at < length; ++at)
                    {
                        if (temp[at] == 'e')
                        {
                            hasExponent = true;
                            break;
                        }
                    }

                    if (!hasExponent)
                    {
                        int dotAt = 0;
                        bool hasDot = false;
                        for (; temp[dotAt] != 0; ++dotAt)
                        {
                            const char ch = temp[dotAt];
                            if (ch == '.' || ch == ',')
                            {
                                hasDot = true;
                                break;
                            }
                        }

                        if (hasDot && temp[length - 1] != '0')
                        {
                            int at = length - 2;
                            for (; at > dotAt; --at)
                            {
                                if (temp[at] != '0')
                                {
                                    break;
                                }
                            }

                            // at least one digit other than zero stays after the point
                            if (at < length - 2 && at != dotAt)
                            {
                                temp[at + 1] = 0;
                            }
                        }
                    }
                }

                // copy to buffer: a comma (from the locale) becomes a point, the exponent loses its leading zeros
                bool exponentNegative = false;
                int exponent = 0;
                for (out = buffer, in = temp; *in != 0; in++)
                {
                    if (*in == ',')
                    {
                        *out++ = '.';
                        continue;
                    }

                    if (*in == 'e')
                    {
                        *out++ = *in++;

                        if (*in == '-' || *in == '+')
                        {
                            if (*in == '-')
                            {
                                exponentNegative = true;
                            }
                            *out++ = *in++;
                        }

                        while (*in == '0')
                        {
                            in++;
                        }

                        while (*in >= '0' && *in <= '9')
                        {
                            exponent = exponent * 10 + (*in - '0');
                            *out++ = *in++;
                        }
                        break;
                    }

                    *out++ = *in;
                }

                // an exponent from e-1 to e-6 is written out instead: "0.", the zeros, then the digits without the point
                if (exponentNegative && exponent > 0 && exponent <= 6)
                {
                    in = temp;
                    out = buffer;
                    if (*in == '-')
                    {
                        in++;
                        out++;
                    }

                    // a single digit before the point, as printf writes an exponent
                    if (*in >= '1' && *in <= '9' && out[1] == '.')
                    {
                        *out++ = '0';
                        *out++ = '.';
                        for (int zeros = 1; zeros < exponent; zeros++)
                        {
                            *out++ = '0';
                        }

                        while (*in != 'e')
                        {
                            if (*in >= '0' && *in <= '9')
                            {
                                *out++ = *in;
                            }
                            in++;
                        }
                    }
                }

                *out = 0;
                return out - buffer;
            }
        }
    }
}
}   // namespace f4m_1420cd380
