# Warning
There is no `NaN` in the language. Simply because `NaN`s are used to store pointers, functions and other types to enhance execution time.

# Default function set

Notation:
- `<expr>` – any expression (number, name, or `( ... )`), evaluated before the call
- `<num>` – expression that must evaluate to a number
- `<int>` – expression that must evaluate to a whole number
- `<str>` – expression that must evaluate to a string
- `<name>` – bare name, evaluated
- `'<expr>` – quoted, **not** evaluated
- `...` – variadic, repeat the previous argument any number of times
- `[ ]` – optional argument

## Function Addendum
- For general purpose functions, use `def` (`def` is for functions only; variables
  use `let`). There is no `return`: the function returns the value of the last
  expression in its body.
```scm
(def (<name> <name> ...) <expr> ...)
(def (hypot a b) (sqrt (+ (* a a) (* b b))))
```
- For tail-recursive functions, use `deft`. It tells the compiler to turn the
  recursion into a loop, so deep recursion doesn't grow the stack. It's an error if a
  recursive call isn't in tail position (the last thing the function does).
```scm
(deft (<name> <name> ...) <expr> ...)
(deft (fact-acc n acc)
  (if (<= n 1) acc (fact-acc (- n 1) (* n acc))))   ; OK: tail call
(deft (fact-bad n)
  (if (<= n 1) 1 (* n (fact-bad (- n 1)))))         ; error: result is used by *
```

## Control flow
```scm
(if <expr> <expr> <expr>)     ; condition, then, else
(= <num> <num>)
(< <num> <num>)
(> <num> <num>)
(<= <num> <num>)
(>= <num> <num>)
```

## Variables & memory
```scm
(let <name> <expr>)           ; declare variable, returns the value
(let <name> '<expr>)          ; bind unevaluated expression
<name>                        ; read a variable
(clear [<name>])              ; unbind one variable, or all when no argument
ans                           ; result of the last evaluated expression
```
Memories A–D from the assignment are plain variables: `(let A (+ 1 2))`, then `(* A 2)`.




## Arithmetic
```scm
(+ <num> <num> ...)           ; sum
(- <num> <num> ...)           ; a - b - c ...; (- a) negates
(* <num> <num> ...)           ; product
(/ <num> <num> ...)           ; a / b / c ...; error on division by zero
(mod <int> <int>)             ; remainder
(abs <num>)
```

## Powers, roots, logarithms
```scm
(pow <num> <num>)             ; base ^ exponent
(sqrt <num>)
(root <num> <num>)            ; n-th root: (root x n)
(exp <num>)                   ; e ^ x
(ln <num>)                    ; natural log
(log10 <num>)
(log <num> <num>)             ; log of x with base b: (log x b)
(fact <int>)                  ; factorial, n >= 0
```

## Trigonometry (radians)
```scm
(deg <num>) ; imply degrees as input
(rad <num>) ; imply radians as input

(sin <num>)
(cos <num>)
(tan <num>)
(asin <num>)
(acos <num>)
(atan <num>)
pi
e
```

## Conversions
```scm
(deg->rad <num>)
(rad->deg <num>)
(c->f <num>)                  ; Celsius    -> Fahrenheit
(f->c <num>)                  ; Fahrenheit -> Celsius
(c->k <num>)                  ; Celsius    -> Kelvin
(k->c <num>)                  ; Kelvin     -> Celsius
(f->k <num>)                  ; Fahrenheit -> Kelvin
(k->f <num>)                  ; Kelvin     -> Fahrenheit
```

## Equations
```scm
(quad <num> <num> <num>)      ; real roots of ax^2 + bx + c = 0, error if none in R
```

## Complex numbers (bonus) // TODO
```scm
(complex <num> <num>)         ; re + im·i (algebraic form)
(polar <num> <num>)           ; r·(cos φ + i·sin φ) (goniometric form)
(re <expr>)
(im <expr>)
(cabs <expr>)                 ; modulus r
(arg <expr>)                  ; argument φ
(conj <expr>)                 ; complex conjugate
(->polar <expr>)              ; algebraic   -> goniometric
(->alg <expr>)                ; goniometric -> algebraic
```
Arithmetic `+ - * /` also accepts complex operands.

## Strings
```scm
"text"                        ; string literal
(concat <str> <str> ...)      ; join strings
(len <str>)                   ; length
(substr <str> <int> [<int>])  ; substring from start index, optional length
(upper <str>)
(lower <str>)
(str <expr>)                  ; value -> string
(num <str>)                   ; string -> number, error if not numeric
```

## I/O & history
```scm
(print <expr> ...)            ; print values
(history [<int>])             ; show last n entries from the history file (all by default)
(clear-history)
```



```scm
(print (+ 1 2 3 4 5 6))
(print (lambda (x y) ))



```
