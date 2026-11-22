#include "include/core/arena_alloc.h"
#include "include/core/types.hpp"
#include "mimalloc.h"
#include <cstdint>
#include <cstdio>
#include <map>
#include <stdlib.h>
#include <string>
#include <string_view>

#define SYMBOL_END_COMMAND '\n'
#define SYMBOL_SEPARATOR ',' // Bye, spaces

#define SYMBOL_QUOTE '\''
#define SYMBOL_DQUOTE '\"'

#define SYMBOL_L_BRACKET '('
#define SYMBOL_R_BRACKET ')'

typedef struct {
        a_heap_t *return_heap; // Allocate the returning value(if needed) on here
} p_info;

typedef struct {
        uint64_t max_recursion_depth;

} _p_depth;

typedef struct {
        char    *input;
        uint32_t len;
} t_expression_input;

typedef struct {
        char    *start;
        uint32_t len;
} _p_sub_expr;

t_value p_eval(p_info *p, t_expression_input *expr);
t_value _p_eval(p_info *p, _p_sub_expr expr);
