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
// TODO: OTHER DIAGRAMS WERE WRONG LAYOUT, Need to regen them

 */

#pragma once
#include <cstdint>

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
 * | Integer    | 4     | # in place
 * | Fraction   | 5     |
 * | Complex    | 6     |
 * | Boolean    | 16    | #in place, just checking the MSB.
 * | Vector     | 17    |
 *
 * @todo Replace the placeholder enumerator with the real prefixes.
 * @note The engine checks for this bit first when an expression is evaluated;
 *       nested expressions fail on the first error.
 * @note You cannot change variables out of your scope, variables are immutable, unless you redefine with setq or def/deft
 */

typedef enum {
        T_NVL = 0,
        T_EXP,
        T_FUN,
        T_STR,
        T_INT,
        T_FRA,
        T_CPX,
        T_BOL = 16,
        T_VECTOR = 17,
        T_ERR = 254,
        T_DBL = 256,
} t_var_prefix; // T_DBL will never be a possibile, but we need to return it as a type sometimes
typedef uint32_t t_ptr;
typedef uint64_t arena_value;
/**
 * @brief Variable Lookup Table: maps variable names to their values.
 *
 * Filled by `let`, read when a bare `<name>` is evaluated.
 */
const arena_value          t_nan_mask = (arena_value)0b111111111111;
const arena_value          t_type_indicator = (arena_value)t_nan_mask << 51;
const arena_value          t_type_mask = (arena_value)255 << 32;
const arena_value          t_ptr_flag = (arena_value)1 << 40;

static inline t_var_prefix get_type(arena_value a)
{
        if (t_type_indicator & a)
                return T_DBL;
        return (t_var_prefix)(a >> 39);
};

typedef struct {            // function names are attached to the pointers we allocate.
        arena_value r_type; // Return type and the value, or the pointer, look above for more info
} t_func;

typedef struct t_node {

} t_execution_analyzer_t_node;
