/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup CStdlibReqStrtoull
 */

/*
 * Copyright (C) 2026 OHB System AG
 * Copyright (C) 2026 embedded brains GmbH & Co. KG
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include <rtems/test.h>

/**
 * @defgroup CStdlibReqStrtoull spec:/c/stdlib/req/strtoull
 *
 * @ingroup TestsuitesValidationNoClock1
 *
 * @brief Tests the action requirement of strtoull().
 *
 * @{
 */

typedef enum {
  CStdlibReqStrtoull_Pre_Base_Invalid,
  CStdlibReqStrtoull_Pre_Base_Zero,
  CStdlibReqStrtoull_Pre_Base_Two,
  CStdlibReqStrtoull_Pre_Base_Ten,
  CStdlibReqStrtoull_Pre_Base_Sixteen,
  CStdlibReqStrtoull_Pre_Base_XDigit,
  CStdlibReqStrtoull_Pre_Base_NA
} CStdlibReqStrtoull_Pre_Base;

typedef enum {
  CStdlibReqStrtoull_Pre_EndPtr_Null,
  CStdlibReqStrtoull_Pre_EndPtr_Ref,
  CStdlibReqStrtoull_Pre_EndPtr_NA
} CStdlibReqStrtoull_Pre_EndPtr;

typedef enum {
  CStdlibReqStrtoull_Pre_Space_None,
  CStdlibReqStrtoull_Pre_Space_Some,
  CStdlibReqStrtoull_Pre_Space_NA
} CStdlibReqStrtoull_Pre_Space;

typedef enum {
  CStdlibReqStrtoull_Pre_Sign_None,
  CStdlibReqStrtoull_Pre_Sign_Plus,
  CStdlibReqStrtoull_Pre_Sign_Minus,
  CStdlibReqStrtoull_Pre_Sign_NA
} CStdlibReqStrtoull_Pre_Sign;

typedef enum {
  CStdlibReqStrtoull_Pre_Prefix_None,
  CStdlibReqStrtoull_Pre_Prefix_Zero,
  CStdlibReqStrtoull_Pre_Prefix_Hex,
  CStdlibReqStrtoull_Pre_Prefix_HexUpper,
  CStdlibReqStrtoull_Pre_Prefix_HexNoDigit,
  CStdlibReqStrtoull_Pre_Prefix_NA
} CStdlibReqStrtoull_Pre_Prefix;

typedef enum {
  CStdlibReqStrtoull_Pre_Value_None,
  CStdlibReqStrtoull_Pre_Value_InRange,
  CStdlibReqStrtoull_Pre_Value_AboveMax,
  CStdlibReqStrtoull_Pre_Value_NA
} CStdlibReqStrtoull_Pre_Value;

typedef enum {
  CStdlibReqStrtoull_Pre_Tail_None,
  CStdlibReqStrtoull_Pre_Tail_Symbol,
  CStdlibReqStrtoull_Pre_Tail_BeyondBase,
  CStdlibReqStrtoull_Pre_Tail_HighBit,
  CStdlibReqStrtoull_Pre_Tail_NA
} CStdlibReqStrtoull_Pre_Tail;

typedef enum {
  CStdlibReqStrtoull_Pre_Letters_Lower,
  CStdlibReqStrtoull_Pre_Letters_Upper,
  CStdlibReqStrtoull_Pre_Letters_NA
} CStdlibReqStrtoull_Pre_Letters;

typedef enum {
  CStdlibReqStrtoull_Post_Result_Zero,
  CStdlibReqStrtoull_Post_Result_Value,
  CStdlibReqStrtoull_Post_Result_Negated,
  CStdlibReqStrtoull_Post_Result_Max,
  CStdlibReqStrtoull_Post_Result_NA
} CStdlibReqStrtoull_Post_Result;

typedef enum {
  CStdlibReqStrtoull_Post_End_Nptr,
  CStdlibReqStrtoull_Post_End_Converted,
  CStdlibReqStrtoull_Post_End_NA
} CStdlibReqStrtoull_Post_End;

typedef enum {
  CStdlibReqStrtoull_Post_Errno_Nop,
  CStdlibReqStrtoull_Post_Errno_Inval,
  CStdlibReqStrtoull_Post_Errno_Range,
  CStdlibReqStrtoull_Post_Errno_NA
} CStdlibReqStrtoull_Post_Errno;

typedef struct {
  uint16_t Skip : 1;
  uint16_t Pre_Base_NA : 1;
  uint16_t Pre_EndPtr_NA : 1;
  uint16_t Pre_Space_NA : 1;
  uint16_t Pre_Sign_NA : 1;
  uint16_t Pre_Prefix_NA : 1;
  uint16_t Pre_Value_NA : 1;
  uint16_t Pre_Tail_NA : 1;
  uint16_t Pre_Letters_NA : 1;
  uint16_t Post_Result : 3;
  uint16_t Post_End : 2;
  uint16_t Post_Errno : 2;
} CStdlibReqStrtoull_Entry;

/**
 * @brief Test context for spec:/c/stdlib/req/strtoull test case.
 */
typedef struct {
  /**
   * @brief This member specifies the `nptr` parameter value.
   */
  const char *nptr;

  /**
   * @brief This member specifies the `endptr` parameter value.
   */
  char **endptr;

  /**
   * @brief This member specifies the `base` parameter value.
   */
  int base;

  /**
   * @brief This member contains the return value.
   */
  unsigned long long retval;

  /**
   * @brief This member contains the object which the `endptr` parameter
   *   references, if it is not null.
   */
  char *end;

  /**
   * @brief This member is true, if the string starts with white-space
   *   characters.
   */
  bool space;

  /**
   * @brief This member contains the sign character of the string, or zero, if
   *   the string has no sign.
   */
  char sign;

  /**
   * @brief This member specifies the kind of the prefix of the string.
   */
  int prefix;

  /**
   * @brief This member specifies the kind of the value which the digits of the
   *   string express.
   */
  int value;

  /**
   * @brief This member specifies the kind of the characters after the digits
   *   of the string.
   */
  int tail;

  /**
   * @brief This member is true, if the letters among the digits are upper
   *   case.
   */
  bool upper;

  /**
   * @brief This member contains the character of the tail with the most
   *   significant bit set.
   */
  char high_bit;

  /**
   * @brief This member contains the value which the digits of the string
   *   express.
   */
  unsigned long long expected;

  /**
   * @brief This member contains the address of the first character after the
   *   converted characters.
   */
  const char *expected_end;

  /**
   * @brief This member provides the storage of the string.
   */
  char buffer[ 80 ];

  /**
   * @brief This member contains the value of errno after the strtoull() call.
   */
  int errno_value;

  /**
   * @brief This member contains the value of errno before the test case.
   */
  int saved_errno;

  struct {
    /**
     * @brief This member defines the pre-condition indices for the next
     *   action.
     */
    size_t pci[ 8 ];

    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 8 ];

    /**
     * @brief This member defines the representative index for the next action.
     */
    size_t rep;

    /**
     * @brief If this member is true, then the current run of the
     *   representatives should be skipped.
     */
    bool skip_rep;

    /**
     * @brief This member records the representatives which ran.
     */
    bool rep_ran[ 44 ];

    /**
     * @brief If this member is true, then the test action loop is executed.
     */
    bool in_action_loop;

    /**
     * @brief This member contains the next transition map index.
     */
    size_t index;

    /**
     * @brief This member contains the current transition map entry.
     */
    CStdlibReqStrtoull_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} CStdlibReqStrtoull_Context;

static CStdlibReqStrtoull_Context CStdlibReqStrtoull_Instance;

static const char *const CStdlibReqStrtoull_PreDesc_Base[] = {
  "InvalidMin",
  "InvalidMinusOne",
  "InvalidOne",
  "InvalidThirtySeven",
  "InvalidMax",
  "Zero",
  "Two",
  "Ten",
  "Sixteen",
  "XDigitThirtyFour",
  "XDigitThirtySix",
  "NA"
};

static const char *const CStdlibReqStrtoull_PreDesc_EndPtr[] =
  { "Null", "Ref", "NA" };

static const char *const CStdlibReqStrtoull_PreDesc_Space[] =
  { "None", "Some", "NA" };

static const char *const CStdlibReqStrtoull_PreDesc_Sign[] =
  { "None", "Plus", "Minus", "NA" };

static const char *const CStdlibReqStrtoull_PreDesc_Prefix[] =
  { "None", "Zero", "Hex", "HexUpper", "HexNoDigit", "NA" };

static const char *const CStdlibReqStrtoull_PreDesc_Value[] = {
  "None",
  "InRangeZero",
  "InRangeOne",
  "InRangeBelow",
  "InRangeMax",
  "AboveMaxLastDigit",
  "AboveMaxMoreDigits",
  "NA"
};

static const char *const CStdlibReqStrtoull_PreDesc_Tail[] =
  { "None", "Symbol", "BeyondBase", "HighBit", "NA" };

static const char *const CStdlibReqStrtoull_PreDesc_Letters[] =
  { "Lower", "Upper", "NA" };

static const char *const *const CStdlibReqStrtoull_PreDesc[] = {
  CStdlibReqStrtoull_PreDesc_Base,
  CStdlibReqStrtoull_PreDesc_EndPtr,
  CStdlibReqStrtoull_PreDesc_Space,
  CStdlibReqStrtoull_PreDesc_Sign,
  CStdlibReqStrtoull_PreDesc_Prefix,
  CStdlibReqStrtoull_PreDesc_Value,
  CStdlibReqStrtoull_PreDesc_Tail,
  CStdlibReqStrtoull_PreDesc_Letters,
  NULL
};

typedef enum {
  CStdlibReqStrtoull_Pre_Base_Invalid_Min,
  CStdlibReqStrtoull_Pre_Base_Invalid_MinusOne,
  CStdlibReqStrtoull_Pre_Base_Invalid_One,
  CStdlibReqStrtoull_Pre_Base_Invalid_ThirtySeven,
  CStdlibReqStrtoull_Pre_Base_Invalid_Max
} CStdlibReqStrtoull_Pre_Base_Invalid_Rep;

typedef enum {
  CStdlibReqStrtoull_Pre_Base_XDigit_ThirtyFour,
  CStdlibReqStrtoull_Pre_Base_XDigit_ThirtySix
} CStdlibReqStrtoull_Pre_Base_XDigit_Rep;

typedef enum {
  CStdlibReqStrtoull_Pre_Value_InRange_Zero,
  CStdlibReqStrtoull_Pre_Value_InRange_One,
  CStdlibReqStrtoull_Pre_Value_InRange_Below,
  CStdlibReqStrtoull_Pre_Value_InRange_Max
} CStdlibReqStrtoull_Pre_Value_InRange_Rep;

typedef enum {
  CStdlibReqStrtoull_Pre_Value_AboveMax_LastDigit,
  CStdlibReqStrtoull_Pre_Value_AboveMax_MoreDigits
} CStdlibReqStrtoull_Pre_Value_AboveMax_Rep;

static const uint8_t CStdlibReqStrtoull_PreRepOffset_Base[] =
  { 0, 5, 6, 7, 8, 9, 11, 12 };

static const uint8_t CStdlibReqStrtoull_PreRepOffset_EndPtr[] = { 0, 1, 2, 3 };

static const uint8_t CStdlibReqStrtoull_PreRepOffset_Space[] = { 0, 1, 2, 3 };

static const uint8_t CStdlibReqStrtoull_PreRepOffset_Sign[] =
  { 0, 1, 2, 3, 4 };

static const uint8_t CStdlibReqStrtoull_PreRepOffset_Prefix[] =
  { 0, 1, 2, 3, 4, 5, 6 };

static const uint8_t CStdlibReqStrtoull_PreRepOffset_Value[] =
  { 0, 1, 5, 7, 8 };

static const uint8_t CStdlibReqStrtoull_PreRepOffset_Tail[] =
  { 0, 1, 2, 3, 4, 5 };

static const uint8_t CStdlibReqStrtoull_PreRepOffset_Letters[] =
  { 0, 1, 2, 3 };

static const uint8_t *const CStdlibReqStrtoull_PreRepOffset[] = {
  CStdlibReqStrtoull_PreRepOffset_Base,
  CStdlibReqStrtoull_PreRepOffset_EndPtr,
  CStdlibReqStrtoull_PreRepOffset_Space,
  CStdlibReqStrtoull_PreRepOffset_Sign,
  CStdlibReqStrtoull_PreRepOffset_Prefix,
  CStdlibReqStrtoull_PreRepOffset_Value,
  CStdlibReqStrtoull_PreRepOffset_Tail,
  CStdlibReqStrtoull_PreRepOffset_Letters
};

static size_t CStdlibReqStrtoull_GetRepresentativeCountOf(
  const CStdlibReqStrtoull_Context *ctx,
  size_t                            index
)
{
  const uint8_t *offsets;
  size_t         state;

  offsets = CStdlibReqStrtoull_PreRepOffset[ index ];
  state = ctx->Map.pcs[ index ];

  return offsets[ state + 1 ] - offsets[ state ];
}

static size_t CStdlibReqStrtoull_GetRepresentative(
  const CStdlibReqStrtoull_Context *ctx,
  size_t                            index
)
{
  size_t count;

  count = CStdlibReqStrtoull_GetRepresentativeCountOf( ctx, index );

  if ( ctx->Map.rep < count ) {
    return ctx->Map.rep;
  }

  return count - 1;
}

static size_t CStdlibReqStrtoull_GetRepresentativeCount(
  const CStdlibReqStrtoull_Context *ctx
)
{
  size_t count;
  size_t i;

  count = 1;

  for ( i = 0; i < 8; ++i ) {
    size_t count_of_condition;

    count_of_condition = CStdlibReqStrtoull_GetRepresentativeCountOf( ctx, i );

    if ( count_of_condition > count ) {
      count = count_of_condition;
    }
  }

  return count;
}

static CStdlibReqStrtoull_Pre_Base_Invalid_Rep
CStdlibReqStrtoull_Pre_Base_Invalid_GetRepresentative(
  const CStdlibReqStrtoull_Context *ctx
)
{
  return (
    CStdlibReqStrtoull_Pre_Base_Invalid_Rep
  ) CStdlibReqStrtoull_GetRepresentative( ctx, 0 );
}

static CStdlibReqStrtoull_Pre_Base_XDigit_Rep
CStdlibReqStrtoull_Pre_Base_XDigit_GetRepresentative(
  const CStdlibReqStrtoull_Context *ctx
)
{
  return (
    CStdlibReqStrtoull_Pre_Base_XDigit_Rep
  ) CStdlibReqStrtoull_GetRepresentative( ctx, 0 );
}

static CStdlibReqStrtoull_Pre_Value_InRange_Rep
CStdlibReqStrtoull_Pre_Value_InRange_GetRepresentative(
  const CStdlibReqStrtoull_Context *ctx
)
{
  return (
    CStdlibReqStrtoull_Pre_Value_InRange_Rep
  ) CStdlibReqStrtoull_GetRepresentative( ctx, 5 );
}

static CStdlibReqStrtoull_Pre_Value_AboveMax_Rep
CStdlibReqStrtoull_Pre_Value_AboveMax_GetRepresentative(
  const CStdlibReqStrtoull_Context *ctx
)
{
  return (
    CStdlibReqStrtoull_Pre_Value_AboveMax_Rep
  ) CStdlibReqStrtoull_GetRepresentative( ctx, 5 );
}

static const uint8_t CStdlibReqStrtoull_PreRepBase[] =
  { 0, 12, 15, 18, 22, 28, 36, 41 };

static const uint8_t CStdlibReqStrtoull_PreRepStates[] =
  { 6, 2, 2, 3, 5, 3, 4, 2 };

static void CStdlibReqStrtoull_ResetRepresentatives(
  CStdlibReqStrtoull_Context *ctx
)
{
  size_t i;

  for ( i = 0; i < 44; ++i ) {
    ctx->Map.rep_ran[ i ] = false;
  }
}

static void CStdlibReqStrtoull_MarkRepresentatives(
  CStdlibReqStrtoull_Context *ctx
)
{
  size_t i;

  if ( ctx->Map.skip_rep ) {
    return;
  }

  for ( i = 0; i < 8; ++i ) {
    size_t rep;

    rep = CStdlibReqStrtoull_PreRepBase[ i ] +
          CStdlibReqStrtoull_PreRepOffset[ i ][ ctx->Map.pcs[ i ] ] +
          CStdlibReqStrtoull_GetRepresentative( ctx, i );
    ctx->Map.rep_ran[ rep ] = true;
  }
}

static void CStdlibReqStrtoull_CheckRepresentatives(
  const CStdlibReqStrtoull_Context *ctx
)
{
  size_t i;

  for ( i = 0; i < 8; ++i ) {
    const uint8_t *offsets;
    const bool    *ran;
    size_t         state;

    offsets = CStdlibReqStrtoull_PreRepOffset[ i ];
    ran = &ctx->Map.rep_ran[ CStdlibReqStrtoull_PreRepBase[ i ] ];

    for ( state = 0; state < CStdlibReqStrtoull_PreRepStates[ i ]; ++state ) {
      size_t k;
      bool   any;

      any = false;

      for ( k = offsets[ state ]; k < offsets[ state + 1 ]; ++k ) {
        any = any || ran[ k ];
      }

      if ( any ) {
        for ( k = offsets[ state ]; k < offsets[ state + 1 ]; ++k ) {
          T_quiet_true(
            ran[ k ],
            "representative %s did not run",
            CStdlibReqStrtoull_PreDesc[ i ][ k ]
          );
        }
      }
    }
  }
}

typedef CStdlibReqStrtoull_Context Context;

enum {
  PREFIX_NONE,
  PREFIX_ZERO,
  PREFIX_HEX,
  PREFIX_HEX_UPPER,
  PREFIX_HEX_NO_DIGIT
};

enum {
  VALUE_NONE,
  VALUE_ZERO,
  VALUE_ONE,
  VALUE_BELOW,
  VALUE_MAX,
  VALUE_ABOVE,
  VALUE_ABOVE_MORE
};

enum { TAIL_NONE, TAIL_SYMBOL, TAIL_BEYOND_BASE, TAIL_HIGH_BIT };

#define VALUE_BELOW_MAX 0x1a2b3c4d5eULL

static char DigitChar( unsigned int digit, bool upper )
{
  if ( digit < 10 ) {
    return (char) ( '0' + digit );
  }

  return (char) ( ( upper ? 'A' : 'a' ) + ( digit - 10 ) );
}

static unsigned int DigitValue( char c )
{
  if ( c >= '0' && c <= '9' ) {
    return (unsigned int) ( c - '0' );
  }

  if ( c >= 'A' && c <= 'Z' ) {
    return (unsigned int) ( c - 'A' ) + 10;
  }

  return (unsigned int) ( c - 'a' ) + 10;
}

static char *AppendDigits(
  char              *p,
  unsigned long long value,
  unsigned int       base,
  bool               upper
)
{
  char   digits[ 65 ];
  size_t n;

  n = 0;

  do {
    digits[ n ] = DigitChar( (unsigned int) ( value % base ), upper );
    ++n;
    value /= base;
  } while ( value != 0 );

  while ( n > 0 ) {
    --n;
    *p = digits[ n ];
    ++p;
  }

  return p;
}

static unsigned int GetConversionBase( const Context *ctx )
{
  if ( ctx->base >= 2 && ctx->base <= 36 ) {
    return (unsigned int) ctx->base;
  }

  if ( ctx->base == 0 ) {
    if ( ctx->prefix == PREFIX_HEX || ctx->prefix == PREFIX_HEX_UPPER ) {
      return 16;
    }

    if ( ctx->prefix == PREFIX_ZERO ) {
      return 8;
    }
  }

  return 10;
}

static void Build( Context *ctx )
{
  char              *p;
  char              *sign_end;
  unsigned int       base;
  unsigned long long value;

  base = GetConversionBase( ctx );
  p = ctx->buffer;
  ctx->expected = 0;
  ctx->expected_end = ctx->buffer;

  if ( ctx->space ) {
    memcpy( p, " \t\n\v\f\r", 6 );
    p += 6;
  }

  if ( ctx->sign != '\0' ) {
    *p = ctx->sign;
    ++p;
  }

  sign_end = p;

  switch ( ctx->prefix ) {
    case PREFIX_ZERO:
      *p = '0';
      ++p;
      break;
    case PREFIX_HEX:
      memcpy( p, "0x", 2 );
      p += 2;
      break;
    case PREFIX_HEX_UPPER:
      memcpy( p, "0X", 2 );
      p += 2;
      break;
    case PREFIX_HEX_NO_DIGIT:
      memcpy( p, "0xg", 4 );
      ctx->expected_end = sign_end + 1;
      ctx->nptr = ctx->buffer;
      return;
    default:
      break;
  }

  switch ( ctx->value ) {
    case VALUE_ZERO:
      value = 0;
      break;
    case VALUE_ONE:
      value = 1;
      break;
    case VALUE_BELOW:
      value = VALUE_BELOW_MAX;
      break;
    default:
      value = ULLONG_MAX;
      break;
  }

  if ( ctx->value != VALUE_NONE ) {
    p = AppendDigits( p, value, base, ctx->upper );

    if ( ctx->value == VALUE_ABOVE_MORE ) {
      memcpy( p, "00", 2 );
      p += 2;
    } else if ( ctx->value == VALUE_ABOVE ) {
      unsigned int last;

      last = DigitValue( p[ -1 ] );

      if ( last + 1 < base ) {
        p[ -1 ] = DigitChar( last + 1, ctx->upper );
      } else {
        *p = '0';
        ++p;
      }
    }

    ctx->expected = value;
    ctx->expected_end = p;

    if (
      ( ctx->prefix == PREFIX_HEX || ctx->prefix == PREFIX_HEX_UPPER ) &&
      base != 16
    ) {
      /* The conversion ends before the character x */
      ctx->expected = 0;
      ctx->expected_end = sign_end + 1;
    }
  }

  switch ( ctx->tail ) {
    case TAIL_SYMBOL:
      *p = '!';
      ++p;
      break;
    case TAIL_BEYOND_BASE:
      *p = DigitChar( base, false );
      ++p;
      break;
    case TAIL_HIGH_BIT:
      *p = ctx->high_bit;
      ++p;
      break;
    default:
      break;
  }

  *p = '\0';
  ctx->nptr = ctx->buffer;
}

static void CheckAllHighBitCharacters( Context *ctx )
{
  unsigned int c;

  for ( c = 0x80; c <= 0xff; ++c ) {
    unsigned long long retval;

    ctx->high_bit = (char) c;
    Build( ctx );
    ctx->end = (char *) ctx;
    errno = -1;
    retval = strtoull( ctx->nptr, ctx->endptr, ctx->base );
    T_eq_ull( retval, ctx->expected );
    T_eq_ptr( ctx->end, ctx->expected_end );
    T_eq_int( errno, -1 );
  }

  ctx->high_bit = (char) 0xe9;
}

static void CStdlibReqStrtoull_Pre_Base_Prepare(
  CStdlibReqStrtoull_Context *ctx,
  CStdlibReqStrtoull_Pre_Base state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_Base_Invalid: {
      /*
       * While the `base` parameter is less than zero, equal to one, or greater
       * than 36.
       */
      switch ( CStdlibReqStrtoull_Pre_Base_Invalid_GetRepresentative( ctx ) ) {
        case CStdlibReqStrtoull_Pre_Base_Invalid_Min: {
          ctx->base = INT_MIN;
          break;
        }

        case CStdlibReqStrtoull_Pre_Base_Invalid_MinusOne: {
          ctx->base = -1;
          break;
        }

        case CStdlibReqStrtoull_Pre_Base_Invalid_One: {
          ctx->base = 1;
          break;
        }

        case CStdlibReqStrtoull_Pre_Base_Invalid_ThirtySeven: {
          ctx->base = 37;
          break;
        }

        case CStdlibReqStrtoull_Pre_Base_Invalid_Max: {
          ctx->base = INT_MAX;
          break;
        }
      }
      break;
    }

    case CStdlibReqStrtoull_Pre_Base_Zero: {
      /*
       * While the `base` parameter is equal to zero.
       */
      ctx->base = 0;
      break;
    }

    case CStdlibReqStrtoull_Pre_Base_Two: {
      /*
       * While the `base` parameter is equal to two.
       */
      ctx->base = 2;
      break;
    }

    case CStdlibReqStrtoull_Pre_Base_Ten: {
      /*
       * While the `base` parameter is equal to ten.
       */
      ctx->base = 10;
      break;
    }

    case CStdlibReqStrtoull_Pre_Base_Sixteen: {
      /*
       * While the `base` parameter is equal to sixteen.
       */
      ctx->base = 16;
      break;
    }

    case CStdlibReqStrtoull_Pre_Base_XDigit: {
      /*
       * While the `base` parameter is greater than or equal to 34 and less
       * than or equal to 36.
       */
      switch ( CStdlibReqStrtoull_Pre_Base_XDigit_GetRepresentative( ctx ) ) {
        case CStdlibReqStrtoull_Pre_Base_XDigit_ThirtyFour: {
          ctx->base = 34;
          break;
        }

        case CStdlibReqStrtoull_Pre_Base_XDigit_ThirtySix: {
          ctx->base = 36;
          break;
        }
      }
      break;
    }

    case CStdlibReqStrtoull_Pre_Base_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Pre_EndPtr_Prepare(
  CStdlibReqStrtoull_Context   *ctx,
  CStdlibReqStrtoull_Pre_EndPtr state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_EndPtr_Null: {
      /*
       * While the `endptr` parameter is NULL.
       */
      ctx->endptr = NULL;
      break;
    }

    case CStdlibReqStrtoull_Pre_EndPtr_Ref: {
      /*
       * While the `endptr` parameter references an object.
       */
      ctx->endptr = &ctx->end;
      break;
    }

    case CStdlibReqStrtoull_Pre_EndPtr_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Pre_Space_Prepare(
  CStdlibReqStrtoull_Context  *ctx,
  CStdlibReqStrtoull_Pre_Space state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_Space_None: {
      /*
       * While the string does not start with a white-space character.
       */
      ctx->space = false;
      break;
    }

    case CStdlibReqStrtoull_Pre_Space_Some: {
      /*
       * While the string starts with six white-space characters, which are a
       * space, a horizontal tab, a newline, a vertical tab, a form feed and a
       * carriage return, in this order.
       */
      ctx->space = true;
      break;
    }

    case CStdlibReqStrtoull_Pre_Space_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Pre_Sign_Prepare(
  CStdlibReqStrtoull_Context *ctx,
  CStdlibReqStrtoull_Pre_Sign state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_Sign_None: {
      /*
       * While the first character of the string, which is not a white-space
       * character, is neither a plus sign nor a minus sign.
       */
      ctx->sign = '\0';
      break;
    }

    case CStdlibReqStrtoull_Pre_Sign_Plus: {
      /*
       * While the first character of the string, which is not a white-space
       * character, is a plus sign.
       */
      ctx->sign = '+';
      break;
    }

    case CStdlibReqStrtoull_Pre_Sign_Minus: {
      /*
       * While the first character of the string, which is not a white-space
       * character, is a minus sign.
       */
      ctx->sign = '-';
      break;
    }

    case CStdlibReqStrtoull_Pre_Sign_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Pre_Prefix_Prepare(
  CStdlibReqStrtoull_Context   *ctx,
  CStdlibReqStrtoull_Pre_Prefix state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_Prefix_None: {
      /*
       * While the string contains no prefix after its sign.
       */
      ctx->prefix = PREFIX_NONE;
      break;
    }

    case CStdlibReqStrtoull_Pre_Prefix_Zero: {
      /*
       * While the string contains the character `0` as prefix after its sign.
       */
      ctx->prefix = PREFIX_ZERO;
      break;
    }

    case CStdlibReqStrtoull_Pre_Prefix_Hex: {
      /*
       * While the string contains the characters `0x` as prefix after its
       * sign.
       */
      ctx->prefix = PREFIX_HEX;
      break;
    }

    case CStdlibReqStrtoull_Pre_Prefix_HexUpper: {
      /*
       * While the string contains the characters `0X` as prefix after its
       * sign.
       */
      ctx->prefix = PREFIX_HEX_UPPER;
      break;
    }

    case CStdlibReqStrtoull_Pre_Prefix_HexNoDigit: {
      /*
       * While the characters of the string after its sign are `0xg`.
       */
      ctx->prefix = PREFIX_HEX_NO_DIGIT;
      break;
    }

    case CStdlibReqStrtoull_Pre_Prefix_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Pre_Value_Prepare(
  CStdlibReqStrtoull_Context  *ctx,
  CStdlibReqStrtoull_Pre_Value state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_Value_None: {
      /*
       * While the string contains no digit after its sign and its prefix.
       */
      ctx->value = VALUE_NONE;
      break;
    }

    case CStdlibReqStrtoull_Pre_Value_InRange: {
      /*
       * While the digits of the string after its sign and its prefix express a
       * value which is less than or equal to ULLONG_MAX.
       */
      switch (
        CStdlibReqStrtoull_Pre_Value_InRange_GetRepresentative( ctx )
      ) {
        case CStdlibReqStrtoull_Pre_Value_InRange_Zero: {
          ctx->value = VALUE_ZERO;
          break;
        }

        case CStdlibReqStrtoull_Pre_Value_InRange_One: {
          ctx->value = VALUE_ONE;
          break;
        }

        case CStdlibReqStrtoull_Pre_Value_InRange_Below: {
          ctx->value = VALUE_BELOW;
          break;
        }

        case CStdlibReqStrtoull_Pre_Value_InRange_Max: {
          ctx->value = VALUE_MAX;
          break;
        }
      }
      break;
    }

    case CStdlibReqStrtoull_Pre_Value_AboveMax: {
      /*
       * While the digits of the string after its sign and its prefix express a
       * value which is greater than ULLONG_MAX.
       */
      switch (
        CStdlibReqStrtoull_Pre_Value_AboveMax_GetRepresentative( ctx )
      ) {
        case CStdlibReqStrtoull_Pre_Value_AboveMax_LastDigit: {
          ctx->value = VALUE_ABOVE;
          break;
        }

        case CStdlibReqStrtoull_Pre_Value_AboveMax_MoreDigits: {
          ctx->value = VALUE_ABOVE_MORE;
          break;
        }
      }
      break;
    }

    case CStdlibReqStrtoull_Pre_Value_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Pre_Tail_Prepare(
  CStdlibReqStrtoull_Context *ctx,
  CStdlibReqStrtoull_Pre_Tail state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_Tail_None: {
      /*
       * While the string ends after its digits.
       */
      ctx->tail = TAIL_NONE;
      break;
    }

    case CStdlibReqStrtoull_Pre_Tail_Symbol: {
      /*
       * While the string contains the character `!` after its digits, and ends
       * thereafter.
       */
      ctx->tail = TAIL_SYMBOL;
      break;
    }

    case CStdlibReqStrtoull_Pre_Tail_BeyondBase: {
      /*
       * While the string contains after its digits a character whose digit
       * value is equal to the base of the conversion, and ends thereafter.
       */
      ctx->tail = TAIL_BEYOND_BASE;
      break;
    }

    case CStdlibReqStrtoull_Pre_Tail_HighBit: {
      /*
       * While the string contains the character with the code 0xE9 after its
       * digits, and ends thereafter.
       */
      ctx->tail = TAIL_HIGH_BIT;
      break;
    }

    case CStdlibReqStrtoull_Pre_Tail_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Pre_Letters_Prepare(
  CStdlibReqStrtoull_Context    *ctx,
  CStdlibReqStrtoull_Pre_Letters state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Pre_Letters_Lower: {
      /*
       * While the letters among the digits of the string are lower case.
       */
      ctx->upper = false;
      break;
    }

    case CStdlibReqStrtoull_Pre_Letters_Upper: {
      /*
       * While the letters among the digits of the string are upper case.
       */
      ctx->upper = true;
      break;
    }

    case CStdlibReqStrtoull_Pre_Letters_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Post_Result_Check(
  CStdlibReqStrtoull_Context    *ctx,
  CStdlibReqStrtoull_Post_Result state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Post_Result_Zero: {
      /*
       * The return value of strtoull() shall be zero.
       */
      T_eq_ull( ctx->retval, 0 );
      break;
    }

    case CStdlibReqStrtoull_Post_Result_Value: {
      /*
       * The return value of strtoull() shall be the value which the digits of
       * the string express.
       */
      T_eq_ull( ctx->retval, ctx->expected );
      break;
    }

    case CStdlibReqStrtoull_Post_Result_Negated: {
      /*
       * The return value of strtoull() shall be the negation of the value
       * which the digits of the string express, computed in the arithmetic of
       * the type unsigned long long.
       */
      T_eq_ull( ctx->retval, 0 - ctx->expected );
      break;
    }

    case CStdlibReqStrtoull_Post_Result_Max: {
      /*
       * The return value of strtoull() shall be ULLONG_MAX.
       */
      T_eq_ull( ctx->retval, ULLONG_MAX );
      break;
    }

    case CStdlibReqStrtoull_Post_Result_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Post_End_Check(
  CStdlibReqStrtoull_Context *ctx,
  CStdlibReqStrtoull_Post_End state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Post_End_Nptr: {
      /*
       * The value of the object referenced by the `endptr` parameter shall be
       * equal to the value of the `nptr` parameter.
       */
      T_eq_ptr( ctx->end, ctx->nptr );
      break;
    }

    case CStdlibReqStrtoull_Post_End_Converted: {
      /*
       * The value of the object referenced by the `endptr` parameter shall be
       * the address of the first character of the string after the converted
       * characters.
       */
      T_eq_ptr( ctx->end, ctx->expected_end );
      break;
    }

    case CStdlibReqStrtoull_Post_End_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Post_Errno_Check(
  CStdlibReqStrtoull_Context   *ctx,
  CStdlibReqStrtoull_Post_Errno state
)
{
  switch ( state ) {
    case CStdlibReqStrtoull_Post_Errno_Nop: {
      /*
       * The value of errno shall not be modified.
       */
      T_eq_int( ctx->errno_value, -1 );
      break;
    }

    case CStdlibReqStrtoull_Post_Errno_Inval: {
      /*
       * The value of errno shall be EINVAL.
       */
      T_eq_int( ctx->errno_value, EINVAL );
      break;
    }

    case CStdlibReqStrtoull_Post_Errno_Range: {
      /*
       * The value of errno shall be ERANGE.
       */
      T_eq_int( ctx->errno_value, ERANGE );
      break;
    }

    case CStdlibReqStrtoull_Post_Errno_NA:
      break;
  }
}

static void CStdlibReqStrtoull_Setup( CStdlibReqStrtoull_Context *ctx )
{
  ctx->saved_errno = errno;
}

static void CStdlibReqStrtoull_Setup_Wrap( void *arg )
{
  CStdlibReqStrtoull_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CStdlibReqStrtoull_Setup( ctx );
}

static void CStdlibReqStrtoull_Prepare( CStdlibReqStrtoull_Context *ctx )
{
  ctx->nptr = NULL;
  ctx->endptr = &ctx->end;
  ctx->base = 10;
  ctx->retval = 0x5a5a5a5a5a5a5a5aULL;
  ctx->space = false;
  ctx->sign = '\0';
  ctx->prefix = PREFIX_NONE;
  ctx->value = VALUE_ONE;
  ctx->tail = TAIL_NONE;
  ctx->upper = false;
  ctx->high_bit = (char) 0xe9;
  ctx->errno_value = 0;
}

static void CStdlibReqStrtoull_Action( CStdlibReqStrtoull_Context *ctx )
{
  if ( ctx->tail == TAIL_HIGH_BIT ) {
    CheckAllHighBitCharacters( ctx );
  }

  Build( ctx );
  ctx->end = (char *) ctx;
  errno = -1;
  ctx->retval = strtoull( ctx->nptr, ctx->endptr, ctx->base );
  ctx->errno_value = errno;
}

static void CStdlibReqStrtoull_Cleanup( CStdlibReqStrtoull_Context *ctx )
{
  errno = ctx->saved_errno;
}

/* clang-format off */

static const CStdlibReqStrtoull_Entry
CStdlibReqStrtoull_Entries[] = {
  { 1, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_NA,
    CStdlibReqStrtoull_Post_End_NA, CStdlibReqStrtoull_Post_Errno_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Value,
    CStdlibReqStrtoull_Post_End_Converted, CStdlibReqStrtoull_Post_Errno_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Zero,
    CStdlibReqStrtoull_Post_End_Nptr, CStdlibReqStrtoull_Post_Errno_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Max,
    CStdlibReqStrtoull_Post_End_Converted, CStdlibReqStrtoull_Post_Errno_Range },
#if defined(RTEMS_QUAL)
  { 0, 0, 0, 0, 0, 0, 1, 0, 0, CStdlibReqStrtoull_Post_Result_Zero,
    CStdlibReqStrtoull_Post_End_Converted, CStdlibReqStrtoull_Post_Errno_Nop },
#else
  { 0, 0, 0, 0, 0, 0, 1, 0, 0, CStdlibReqStrtoull_Post_Result_Zero,
    CStdlibReqStrtoull_Post_End_Nptr, CStdlibReqStrtoull_Post_Errno_Nop },
#endif
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Max,
    CStdlibReqStrtoull_Post_End_NA, CStdlibReqStrtoull_Post_Errno_Range },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Zero,
    CStdlibReqStrtoull_Post_End_Converted, CStdlibReqStrtoull_Post_Errno_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Negated,
    CStdlibReqStrtoull_Post_End_Converted, CStdlibReqStrtoull_Post_Errno_Nop },
#if defined(RTEMS_QUAL)
  { 0, 0, 0, 1, 1, 1, 1, 1, 1, CStdlibReqStrtoull_Post_Result_Zero,
    CStdlibReqStrtoull_Post_End_NA, CStdlibReqStrtoull_Post_Errno_Inval },
#else
  { 1, 0, 1, 1, 1, 1, 1, 1, 1, CStdlibReqStrtoull_Post_Result_NA,
    CStdlibReqStrtoull_Post_End_NA, CStdlibReqStrtoull_Post_Errno_NA },
#endif
#if defined(RTEMS_QUAL)
  { 0, 0, 0, 1, 1, 1, 1, 1, 1, CStdlibReqStrtoull_Post_Result_Zero,
    CStdlibReqStrtoull_Post_End_Nptr, CStdlibReqStrtoull_Post_Errno_Inval },
#else
  { 1, 0, 1, 1, 1, 1, 1, 1, 1, CStdlibReqStrtoull_Post_Result_NA,
    CStdlibReqStrtoull_Post_End_NA, CStdlibReqStrtoull_Post_Errno_NA },
#endif
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Zero,
    CStdlibReqStrtoull_Post_End_NA, CStdlibReqStrtoull_Post_Errno_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, CStdlibReqStrtoull_Post_Result_Value,
    CStdlibReqStrtoull_Post_End_NA, CStdlibReqStrtoull_Post_Errno_Nop }
};

static const uint8_t
CStdlibReqStrtoull_Map[] = {
  8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0,
  0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 11, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 2,
  0, 2, 0, 2, 0, 1, 0, 1, 0, 1, 0, 1, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 1, 0, 0, 0, 0,
  0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 7, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0,
  0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 3, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 1, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* clang-format on */

static size_t CStdlibReqStrtoull_Scope( void *arg, char *buf, size_t n )
{
  CStdlibReqStrtoull_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    size_t pcd[ 8 ];
    size_t i;

    for ( i = 0; i < 8; ++i ) {
      pcd[ i ] = CStdlibReqStrtoull_PreRepOffset[ i ][ ctx->Map.pcs[ i ] ] +
                 CStdlibReqStrtoull_GetRepresentative( ctx, i );
    }

    return T_get_scope( CStdlibReqStrtoull_PreDesc, buf, n, pcd );
  }

  return 0;
}

static T_fixture CStdlibReqStrtoull_Fixture = {
  .setup = CStdlibReqStrtoull_Setup_Wrap,
  .stop = NULL,
  .teardown = NULL,
  .scope = CStdlibReqStrtoull_Scope,
  .initial_context = &CStdlibReqStrtoull_Instance
};

static inline CStdlibReqStrtoull_Entry CStdlibReqStrtoull_PopEntry(
  CStdlibReqStrtoull_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return CStdlibReqStrtoull_Entries[ CStdlibReqStrtoull_Map[ index ] ];
}

static void CStdlibReqStrtoull_SetPreConditionStates(
  CStdlibReqStrtoull_Context *ctx
)
{
  ctx->Map.pcs[ 0 ] = ctx->Map.pci[ 0 ];

  if ( ctx->Map.entry.Pre_EndPtr_NA ) {
    ctx->Map.pcs[ 1 ] = CStdlibReqStrtoull_Pre_EndPtr_NA;
  } else {
    ctx->Map.pcs[ 1 ] = ctx->Map.pci[ 1 ];
  }

  if ( ctx->Map.entry.Pre_Space_NA ) {
    ctx->Map.pcs[ 2 ] = CStdlibReqStrtoull_Pre_Space_NA;
  } else {
    ctx->Map.pcs[ 2 ] = ctx->Map.pci[ 2 ];
  }

  if ( ctx->Map.entry.Pre_Sign_NA ) {
    ctx->Map.pcs[ 3 ] = CStdlibReqStrtoull_Pre_Sign_NA;
  } else {
    ctx->Map.pcs[ 3 ] = ctx->Map.pci[ 3 ];
  }

  if ( ctx->Map.entry.Pre_Prefix_NA ) {
    ctx->Map.pcs[ 4 ] = CStdlibReqStrtoull_Pre_Prefix_NA;
  } else {
    ctx->Map.pcs[ 4 ] = ctx->Map.pci[ 4 ];
  }

  if ( ctx->Map.entry.Pre_Value_NA ) {
    ctx->Map.pcs[ 5 ] = CStdlibReqStrtoull_Pre_Value_NA;
  } else {
    ctx->Map.pcs[ 5 ] = ctx->Map.pci[ 5 ];
  }

  if ( ctx->Map.entry.Pre_Tail_NA ) {
    ctx->Map.pcs[ 6 ] = CStdlibReqStrtoull_Pre_Tail_NA;
  } else {
    ctx->Map.pcs[ 6 ] = ctx->Map.pci[ 6 ];
  }

  if ( ctx->Map.entry.Pre_Letters_NA ) {
    ctx->Map.pcs[ 7 ] = CStdlibReqStrtoull_Pre_Letters_NA;
  } else {
    ctx->Map.pcs[ 7 ] = ctx->Map.pci[ 7 ];
  }
}

static void CStdlibReqStrtoull_TestVariant( CStdlibReqStrtoull_Context *ctx )
{
  CStdlibReqStrtoull_Pre_Base_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  CStdlibReqStrtoull_Pre_EndPtr_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  CStdlibReqStrtoull_Pre_Space_Prepare( ctx, ctx->Map.pcs[ 2 ] );
  CStdlibReqStrtoull_Pre_Sign_Prepare( ctx, ctx->Map.pcs[ 3 ] );
  CStdlibReqStrtoull_Pre_Prefix_Prepare( ctx, ctx->Map.pcs[ 4 ] );
  CStdlibReqStrtoull_Pre_Value_Prepare( ctx, ctx->Map.pcs[ 5 ] );
  CStdlibReqStrtoull_Pre_Tail_Prepare( ctx, ctx->Map.pcs[ 6 ] );
  CStdlibReqStrtoull_Pre_Letters_Prepare( ctx, ctx->Map.pcs[ 7 ] );

  if ( ctx->Map.skip_rep ) {
    return;
  }

  CStdlibReqStrtoull_Action( ctx );
  CStdlibReqStrtoull_Post_Result_Check( ctx, ctx->Map.entry.Post_Result );
  CStdlibReqStrtoull_Post_End_Check( ctx, ctx->Map.entry.Post_End );
  CStdlibReqStrtoull_Post_Errno_Check( ctx, ctx->Map.entry.Post_Errno );
}

/**
 * @fn void T_case_body_CStdlibReqStrtoull( void )
 */
T_TEST_CASE_FIXTURE( CStdlibReqStrtoull, &CStdlibReqStrtoull_Fixture )
{
  CStdlibReqStrtoull_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;
  CStdlibReqStrtoull_ResetRepresentatives( ctx );

  for (
    ctx->Map.pci[ 0 ] = CStdlibReqStrtoull_Pre_Base_Invalid;
    ctx->Map.pci[ 0 ] < CStdlibReqStrtoull_Pre_Base_NA;
    ++ctx->Map.pci[ 0 ]
  ) {
    for (
      ctx->Map.pci[ 1 ] = CStdlibReqStrtoull_Pre_EndPtr_Null;
      ctx->Map.pci[ 1 ] < CStdlibReqStrtoull_Pre_EndPtr_NA;
      ++ctx->Map.pci[ 1 ]
    ) {
      for (
        ctx->Map.pci[ 2 ] = CStdlibReqStrtoull_Pre_Space_None;
        ctx->Map.pci[ 2 ] < CStdlibReqStrtoull_Pre_Space_NA;
        ++ctx->Map.pci[ 2 ]
      ) {
        for (
          ctx->Map.pci[ 3 ] = CStdlibReqStrtoull_Pre_Sign_None;
          ctx->Map.pci[ 3 ] < CStdlibReqStrtoull_Pre_Sign_NA;
          ++ctx->Map.pci[ 3 ]
        ) {
          for (
            ctx->Map.pci[ 4 ] = CStdlibReqStrtoull_Pre_Prefix_None;
            ctx->Map.pci[ 4 ] < CStdlibReqStrtoull_Pre_Prefix_NA;
            ++ctx->Map.pci[ 4 ]
          ) {
            for (
              ctx->Map.pci[ 5 ] = CStdlibReqStrtoull_Pre_Value_None;
              ctx->Map.pci[ 5 ] < CStdlibReqStrtoull_Pre_Value_NA;
              ++ctx->Map.pci[ 5 ]
            ) {
              for (
                ctx->Map.pci[ 6 ] = CStdlibReqStrtoull_Pre_Tail_None;
                ctx->Map.pci[ 6 ] < CStdlibReqStrtoull_Pre_Tail_NA;
                ++ctx->Map.pci[ 6 ]
              ) {
                for (
                  ctx->Map.pci[ 7 ] = CStdlibReqStrtoull_Pre_Letters_Lower;
                  ctx->Map.pci[ 7 ] < CStdlibReqStrtoull_Pre_Letters_NA;
                  ++ctx->Map.pci[ 7 ]
                ) {
                  ctx->Map.entry = CStdlibReqStrtoull_PopEntry( ctx );

                  if ( ctx->Map.entry.Skip ) {
                    continue;
                  }

                  CStdlibReqStrtoull_SetPreConditionStates( ctx );

                  for (
                    ctx->Map.rep = 0;
                    ctx->Map.rep <
                    CStdlibReqStrtoull_GetRepresentativeCount( ctx );
                    ++ctx->Map.rep
                  ) {
                    ctx->Map.skip_rep = false;
                    CStdlibReqStrtoull_Prepare( ctx );
                    CStdlibReqStrtoull_TestVariant( ctx );
                    CStdlibReqStrtoull_Cleanup( ctx );

                    CStdlibReqStrtoull_MarkRepresentatives( ctx );
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  CStdlibReqStrtoull_CheckRepresentatives( ctx );
}

/** @} */
