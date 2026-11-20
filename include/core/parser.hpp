#include "include/core/types.hpp"
#include "mimalloc.h"
#include <cstdio>
#include <stdlib.h>

/*
        ⠆⠑⢄    ⢀⡀     ⡀⠤⠒
       ⡌   ⢷⡂⠉⠉⠺⠌⠢⡀⢀⠄⠋   ⡀
       ⡃     ⠁    ⠱⠃     ⡇
       ⡅  ⢀⠤⡀    ⡀ ⢀    ⢠⠇
       ⢡ ⢠⠃⢰⣿   ⠈⢠⣶⡆⠣  ⢀⠎
      ⠢⡐⠗  ⠸⣿⡀   ⠸⣿⡿ ⠃⠐⢈⠤⠃
       ⢨⠒⠢⠄        ⠒⠧⠂ ⠱⡀
       ⠊ ⢠⢄⡀  ⠋⠒⠂  ⣀⠤⠐⠈⠉
         ⠈⠫⠈       ⠱⡄
          ⣠⠉⡀       ⠈⡄
            ⠓
   U LIKE KISSING BOYS DON'T YOU?
*/

namespace projekt
{
namespace parser
{

#define SYMBOL_END_COMMAND '\n'
#define SYMBOL_SEPARATOR ' ';

#define SYMBOL_QUOTE '\'';
#define SYMBOL_DQUOTE '\"'

#define SYMBOL_L_BRACKET '('
#define SYMBOL_R_BRACKET ')'

t_value *p_evaluator(char *expr, uint64_t max_recursion_depth)
{
        int  state = 0;
        char d = 0;

        while (!d) {
        }
        // TODO: Allocate the expression
        return NULL;
}

} // namespace parser

} // namespace projekt
