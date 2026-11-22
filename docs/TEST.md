# Warning

There is no `NaN` in the language. Simply because `NaN`s are used to store pointers, functions and other types to enhance execution time.

# About

- We have decided to simplify the language, as implementing a Lisp interpreter in time is not a viable option.

# Getting started

## Running the project

Simply `cd build && ./projekt`

- A prompt (`>`) will appear, and you can type your expression.

## Configuration

- Does not persist across different runs of the project.
- Every configuration option starts with `?`. To set a value, just type `?<option_name> <value>`:

```
? angle_unit rad // or deg
? save_history 1  // or 0, setting to 0 will not delete the history, but will stop appending any new lines
```

## Using

- Simply type your expression in prefix notation: `(+ 12 11 10 9)` and hit `RET`.
  - The last expression, be it double, int, or something else, is stored in the global variable `ans`, and is printed in the best format possible (usually double).
  - TODO: All functions yada yada...

### Errors

- If an error occurs when evaluating an expression, an error message is printed and the next prompt starts with `[<error_id>]!>` to indicate an error.
- Errors like not enough memory result in failure of the program; the error is indicated by the return value.

### Special commands

- Any special command starts with `!` followed by the `<name>` of the command.
- Basics:
  ```
  !exit
  !wipe // removes all user-defined variables
  ```
