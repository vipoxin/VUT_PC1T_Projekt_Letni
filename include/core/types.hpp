/*
 *  We use decimal notation if not specified otherwise

DOUBLE(as per IEEE 754):

0                   1                   2                   3                   4                   5                   6
0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|S|         Exp         |                                                  Base                                                 |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                                                             64bits                                                            |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

INTEGER:
Reserved is filled with 1s

0                   1                   2                   3                   4                   5                   6
0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|      Fill With 1s     |Reserv.|      Type     |    Reserved   |                              Int                              |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                                                             64bits                                                            |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

OTHER TYPES:
Reserved is filled with 1s

0                   1                   2                   3                   4                   5                   6
0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|      Fill With 1s     |Reserv.|      Type     |    Reserved   |                              Ptr                              |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                                                             64bits                                                            |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

 */

#pragma once
#include <map>

/**
 * @brief Numeric value of an evaluated expression.
 */
typedef double t_value;

/**
 * @brief 8-bit prefix that defines the type, used only when the value is a qNaN(S:1,Exp:11x1)
 *
 * ### Errors
 *
 * Range 255-254 is reserved for errors.
 * The LSB(last one) indicates whether the error is recoverable:
 * - `0` = recoverable.
 * - `1` = unrecoverable (usually this is the case).
 *
 * ### Other types
 *
 * | Type       | Value |
 * | ---------- | ----- |
 * | Nval       | 0     | #No value
 * | Expression | 1     |
 * | Function   | 2     |
 * | String     | 3     |
 * | Integer    | 4     |
 * | Fraction   | 5     |
 * | Complex    | 6     |
 * | Boolean    | 16    |
 * | Vector     | 17    |
 *
 * @todo Replace the placeholder enumerator with the real prefixes.
 * @note The engine checks for this bit first when an expression is evaluated;
 *       nested expressions fail on the first error.
 * @note You cannot change variables out of your scope, variables are immutable, unless you redefine with setq or def/deft
 */

typedef enum { T_NVL = 0, T_EXP, T_FUN, T_STR, T_INT, T_FRA, T_CPX, T_BOL = 16, T_VECTOR = 17 } t_var_prefix;

/**
 * @brief Variable Lookup Table: maps variable names to their values.
 *
 * Filled by `let`, read when a bare `<name>` is evaluated.
 */

class t_vlt
{
      public:
        std::map<std::string, t_value> vlt; ///< Name → value.
};
typedef struct {
        size_t len;
        size_t s;
} t_string;

typedef bool t_bool;
typedef struct {
        t_var_prefix type;
        void        *data;
} t_expression;

typedef struct {

} t_argument;

typedef t_argument t_argument_list[];
